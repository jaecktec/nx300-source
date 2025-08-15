<!DOCTYPE html PUBLIC "-//W3C//DTD XHTML 1.0 Strict//EN" "http://www.w3.org/TR/xhtml1/DTD/xhtml1-strict.dtd">
<html xmlns="http://www.w3.org/1999/xhtml">



<?php
///////////////////// Get informations.. //////////////////////////////

$IsParamError = false;
$ParamErrorMsg = "Error";
if ( !isset($_GET["release"]) || empty($_GET["release"]) ) {
	$IsParamError = true;
	$ParamErrorMsg = "Error: release is not set";
}
else if ( !isset($_GET["commit"]) || empty($_GET["commit"]) ) {
	$IsParamError = true;
	$ParamErrorMsg = "Error: commit is not set";
}
else {
	$ReleaseVersion = $_GET["release"];
	$LastCommitId = $_GET["commit"];

	class AutoTestDB extends SQLite3
	{
		function __construct()
		{
			$this->open('/home/autotest/autotest/db/.autotest_db');
		}
	}

	$db = new AutoTestDB();
	$result = $db->query("select * from queue2 where last_commit_id='$LastCommitId' and release_version='$ReleaseVersion'");

	$TestName = "$ReleaseVersion-$LastCommitId";
	$LastCommitTimeStamp = "";
	$TestStartedTimeStamp = "";
	$Status = "";
	$LastCommitMsg = "";
	$GerritLink = "";
	$BinPkgLink = "";
	$DbgPkgLink = "";
	$NumOfResult = 0;
	while ($row = $result->fetchArray()) {
		$LastCommitTime = "{$row['last_commit_time']}";
		$LastCommitTimeStamp = strftime("%y/%m/%d %T", $LastCommitTime);
		$TestStartedTime = "{$row['started_time']}";
		$TestStartedTimeStamp = strftime("%y/%m/%d %T", $TestStartedTime);
		$Status = "{$row['status']}";
		$LastCommitMsg = "{$row['last_commit_msg']}";
		$GerritLink = "{$row['gerrit_link']}";
		$BinPkgLink = "{$row['binpkg_link']}";
		$DbgPkgLink = "{$row['dbgpkg_link']}";
		$NumOfResult++;
	}

	$BinPkgLink = strstr($BinPkgLink, "/testpkgs/");
	$DbgPkgLink = strstr($DbgPkgLink, "/testpkgs/");
	$BinPkgFile = strstr($BinPkgLink, "libwebkit-engine");
	$DbgPkgFile = strstr($DbgPkgLink, "libwebkit-engine");

	if ( $NumOfResult != 1 ) {
		$IsParamError = true;
		$ParamErrorMsg = "Error: DB Error (Invalied query result number ($NumOfResult))";
	}


	if ( !is_dir("/var/www/$TestName") ) {
		$IsParamError = true;
		$ParamErrorMsg = "Error: There is no test directory - $TestName";
	}
}
?>


<?php
if ( $IsParamError ) {
	/////////////////////////// Error on Get Informations /////////////////////////////////
?>
	<head>
	<title>Error</title>
	<link rel="stylesheet" type="text/css" href="../test.css" />
	</head>
	<body>
	<?php print $ParamErrorMsg; ?>
<?php
}
else {
	///////////////////////////// Display Informations  /////////////////////////
?>
	<head>
	<title><?php print "$TestName"; ?></title>
	<link rel="stylesheet" type="text/css" href="../test.css" />
	</head>
	<body>
	<h1><?php print "$TestName"; ?></h1>
	<p>
	<h2>Test infomation</h2>
	<ul>
	<li>Release version : <?php print $ReleaseVersion; ?></li>
	<li>Last commit : <?php print "<a href='$GerritLink'>[$LastCommitId]  $LastCommitMsg</a>"; ?></li>
	<li>Binary package : <?php print "<a href='$BinPkgLink'>$BinPkgFile</a>"; ?></li>
	<li>Debug package : <?php print "<a href='$DbgPkgLink'>$DbgPkgFile</a>"; ?></li>
	<li>Status : <?php print $Status; ?></li>
	</ul>
	</p>


<?php
	//////////////////////////////     Check initial test   ////////////////////////////////////
	$result = $db->query("select * from result where release_version='$ReleaseVersion' and last_commit_id='$LastCommitId' and test_id like 'usb%-initial' group by result");
	$NumOfInitialErrorTest = 0;
	while ($row = $result->fetchArray()) {
		$InitialResult = "{$row['result']}";
		if ( strcmp($InitialResult, "crash") != 0 && strcmp($InitialResult, "silent") != 0 )
			continue;

		$InitialErrorResult[$NumOfInitialErrorTest] = "$InitialResult";
		$InitialErrorTestId[$NumOfInitialErrorTest] = "{$row['test_id']}";
		$InitialErrorCrash[$NumOfInitialErrorTest] = "{$row['crash']}";
		$NumOfInitialErrorTest++;
	}


	if ($NumOfInitialErrorTest > 0) {
		//////////////////////////////    Initial test failed   ///////////////////////////////////
?>
		<p>
		<h2>Failed to initial launch</h2>
		<ul>
<?php
		for ($i = 0; $i < $NumOfInitialErrorTest; $i++) {
			if (strcmp($InitialErrorResult[$i], "crash") == 0)
				print "<li><a href='/$TestName/{$InitialErrorTestId[$i]}/{$InitialErrorCrash[$i]}.tar.gz'>crash : {$InitialErrorCrash[$i]}</a></li>";
			else if (strcmp($InitialErrorResult[$i], "silent") == 0)
				print "<li><a href='/$TestName/{$InitialErrorTestId[$i]}/dlog.txt'>silent : dlog</a></li>";
		}
?>
		</ul>
		</p>
<?php
	}
	else {
		/////////////////////////////////    Display test results   ///////////////////////////////
?>
<p><h2><?php print $_GET['result'] ?> list</h2>
<table>
	<tr class='title'>
		<td class='td_url'>Url</td>
		<td class='td_result'>Result</td>
		<td class='td_capture'>Capture</td>
	</tr>
<?php
	$result = $db->query("select * from result where release_version='$ReleaseVersion' and last_commit_id='$LastCommitId' and result='{$_GET['result']}' and test_id not like 'usb%-initial'");
	while ($row = $result->fetchArray()) {
		$TestIdHome="/$TestName/{$row['test_id']}"
?>
	<tr class='list'>
<?php
	 print "<td><a href='{$row['url']}'>{$row['url']}</a></td>";
?>
	<td><p><ul>
<?php
	if ( strcmp($row['result'], "crash") == 0 ) {
		print "<li><a href='$TestIdHome/log.txt'>Crashed</a></li>";
		print "<li><a href='$TestIdHome/{$row['crash']}.tar.gz'>{$row['crash']}</a></li>";
		print "<li><a href='$TestIdHome/dlog.txt'>dlog</a></li>";
	}
	else if ( strcmp($row['result'], "error") == 0 ) {
		$Logs=file("/var/www/$TestIdHome/log.txt");
		$ErrMsg="Error";
		foreach ($Logs as $LogLineNum => $LogLine) {
			$LogType=strstr($LogLine, ':', true);
			if (strcmp($LogType, "Error") == 0) {
				$ErrMsg=strstr($LogLine, ':');
				$ErrMsg=substr($ErrMsg, 1);
			}
		}
		print "<li><a href='$TestIdHome/log.txt'>$ErrMsg</a></li>";
	}
	else if ( strcmp($row['result'], "null") == 0 ) {
		print "<li>This url was not tested.</li>";
	}
	else if ( strcmp($row['result'], "timeout") == 0 ) {
		print "<li><a href='$TestIdHome/log.txt'>Timeout (180 sec)</a></li>";
	}
	else if ( strcmp($row['result'], "silent") == 0 ) {
		print "<li><a href='$TestIdHome/log.txt'>Killed without crash</a></li>";
		print "<li><a href='$TestIdHome/dlog.txt'>dlog</a></li>";
	}
?>
	</ul></p></td>
<?php
	print "<td><a href='$TestIdHome/screen.png'><img class='capture' src='$TestIdHome/screen.png'/></a></td>";
?>
	</tr>
<?php
	}
?>
</table>
</p>

<?php
	}
}
?>


</body></html>







