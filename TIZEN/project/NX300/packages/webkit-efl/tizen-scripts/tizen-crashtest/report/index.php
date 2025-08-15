<html><head><title>TIZEN Crash Test</title>
<link rel="stylesheet" type="text/css" href="test.css" /></head>
<body>
<h1>TIZEN Crash Test</h1>
<h2>Index</h2>
<p><dl>
<dt>Time</dt>
<dd>Test started time</dd>
<dt>Test Type</dt>
<dt>Last Commit</dt><dd>Last commit message.</dd>
<dt>Release Version</dt><dd>Base release version.</dd>
<dd>Test type
<ul>
<li>Full : Full test for 1000 sites</li>
<li>Partial: Partial test (only crashed sites)</li>
</ul>
</dd>
<dt>Information</dt>
<dd>Test information.
<ul>
<li>crash : Number of failed tests by crash. (Browser was crashed while page loading)</li>
<li>timeout : Number of failed tests by timeout. (Load finished event is not received till 180 seconds)</li>
<li>silent : Number of failed tests by silent kill. (Browser was unexpectedly exited without crash. e.g. OOM)</li>
<li>error : Number of failed tests by test system error.</li>
<li>success : Number of successed tests.</li>
<li>null : Number of not tested item (system error).</li>
</ul>
</dd>
</dl></p>



<h2>Test list</h2>
<?php
$StartPos=0;
if (isset($_GET["s"]) && is_numeric($_GET["s"]) && $_GET["s"] > 0)
		$StartPos=$_GET["s"];

$ListLen=10;
if (isset($_GET["l"]) && is_numeric($_GET["l"]) && $_GET["l"] > 0)
	       $ListLen=$_GET["l"];

$IsFullDisplay=false;
if (isset($_GET["full_display"]))
	$IsFullDisplay=true;

class AutoTestDB extends SQLite3
{
	function __construct()
	{
		$this->open('/home/autotest/autotest/db/.autotest_db');
	}
}

function ellipsis($text, $max=100, $append='...')
{
	if (strlen($text) <= $max) return $text;
	$out = substr($text,0,$max);
	if (strpos($text,' ') === FALSE) return $out.$append;
	return preg_replace('/\w+$/','',$out).$append;
}


$db = new AutoTestDB();

if ($IsFullDisplay)
	$result = $db->query("select * from queue2 order by test_index desc, release_version desc");
else
	$result = $db->query("select * from queue2 where status='finished' order by test_index desc, release_version desc");


$NumOfTests = 0;
while ($row = $result->fetchArray()) {
	$TestStartedTime = "{$row['started_time']}";
	$TestStartedTimeStamp[$NumOfTests] = strftime("%y/%m/%d %T", $TestStartedTime);
	$Status[$NumOfTests] = "{$row['status']}";
	$ReleaseVersion[$NumOfTests] = "{$row['release_version']}";
	$LastCommitId[$NumOfTests] = "{$row['last_commit_id']}";
	//$LastCommitMsg[$NumOfTests] = "{$row['last_commit_msg']}";
	$LastCommitMsg[$NumOfTests] = ellipsis($row['last_commit_msg'], 100);
	$GerritLink[$NumOfTests] = "{$row['gerrit_link']}";
	$NumOfTests++;
}



for ($i = 0; $i < $NumOfTests; $i += $ListLen) {
	$PageNum = ($i / $ListLen) + 1;
	if ($i >= $StartPos && $i < $StartPos + $ListLen)
		print "[$PageNum]";
	else {
		if ($IsFullDisplay)
			print "<a href='index.php?full_display&s=$i&l=$ListLen'>[$PageNum]</a>";
		else
			print "<a href='index.php?s=$i&l=$ListLen'>[$PageNum]</a>";
	}
	print " ";
}
?>
<br>
<table>
	<tr>
		<th>Time</th>
		<th>Last Commit</th>
		<th>Release Version</th>
		<th>Test Type</th>
		<th>Infomation</th>
	</tr>

<?php
for ($i = $StartPos, $j = 0; $i < $NumOfTests && $j < $ListLen; $i++) {
	$j++;
	print "<tr>";
	$StatusTag="<td>";
	$StatusTag="$StatusTag {$Status[$i]}";
	$NumOfTestResults=0;
	if  ( strcmp($Status[$i], "doing") == 0 || strcmp($Status[$i], "finished") == 0 ) {
		$StatusTag="$StatusTag <ul>";

		$result = $db->query("select result, count(result) from result where release_version='$ReleaseVersion[$i]' and last_commit_id='$LastCommitId[$i]' and ( result='crash' or result='silent' ) and test_id like 'usb%-initial' group by result");
		$NumOfInitialError = 0;
		while ($row = $result->fetchArray()) {
			$InitialErrorResult[$NumOfInitialError] = $row[0];
			$NumOfInitialError++;
		}

		if ($NumOfInitialError > 0) {
			$StatusTag="$StatusTag <li class='initial_error'><a href='result.php?release={$ReleaseVersion[$i]}&commit={$LastCommitId[$i]}'>Initial launch error (";
			for ($j = 0; $j < $NumOfInitialError; $j++) {
				if ($j > 0)
					$StatusTag="$StatusTag, ";
				$StatusTag= "$StatusTag{$InitialErrorResult[$j]}";
			}
			$StatusTag="$StatusTag )</a></li>";
		}
		else {
			$result = $db->query("select result, count(result) as count from result where release_version='$ReleaseVersion[$i]' and last_commit_id='$LastCommitId[$i]' and test_id not like 'usb%-initial' group by result");
			//$result = $db->query("select result, count(result) as count from result where test_id not like 'usb%-initial'");
			while ($row = $result->fetchArray()) {
				if (!is_null($row['result'])) {
					if (strcmp($row['result'], "success") == 0)
						$StatusTag="$StatusTag <li class='{$row['result']}'>{$row['result']} : {$row['count']}</li>";
					else
						$StatusTag="$StatusTag <li class='{$row['result']}'><a href='result.php?release={$ReleaseVersion[$i]}&commit={$LastCommitId[$i]}&result={$row['result']}&status={$Status[$i]}'>{$row['result']} : {$row['count']}</a></li>";
					$NumOfTestResults += $row['count'];
				}
			}
		}
		$StatusTag="$StatusTag </ul>";
	}
	print "<td>{$TestStartedTimeStamp[$i]}</td>";
	print "<td><a href='{$GerritLink[$i]}'>{$LastCommitId[$i]} {$LastCommitMsg[$i]}</a></td>";
	print "<td>{$ReleaseVersion[$i]}</td>";
	if ( $NumOfTestResults < 1000 )
		print "<td class='partial'>Partial</td>";
	else
		print "<td class='full'>Full</td>";
	print $StatusTag;
	print "</td>";
	print "</tr>";
}
?>

</table>

</body></html>







