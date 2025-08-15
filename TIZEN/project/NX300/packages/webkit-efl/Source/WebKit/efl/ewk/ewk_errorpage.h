/*
* WebKit Ewk
*
* Copyright (c)2011 Samsung Electronics Co., Ltd.
*
* Contact: DongJae Kim<dongjae1.kim@samsung.com>
*
* This library is free software; you can redistribute it and/or modify it under
* the terms of the GNU Lesser General Public License as published by the
* Free Software Foundation; either version 2.1 of the License, or (at your option)
* any later version.
*
* This library is distributed in the hope that it will be useful, but WITHOUT ANY
* WARRANTY; without even the implied warranty of MERCHANTABILITY or
* FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public
* License for more details.
*
* You should have received a copy of the GNU Lesser General Public License
* along with this library; if not, write to the Free Software Foundation, Inc., 51
* Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA
*
*/


#ifndef ewk_errorpage_h
#define ewk_errorpage_h

#if ENABLE(TIZEN_INTERNATIONAL_TEXT_SUPPORT)

#include "ewk_i18n.h"
#define ERROR_PAGE_STR(String)        WEBKIT_STR(String)

#else

#define ERROR_PAGE_STR(String)        String

#endif

#define WEBKITSTR_ERROR_PAGE_TITLE        ERROR_PAGE_STR("Error Page")
#define WEBKITSTR_ERROR_PAGE_SUBFRAME_MESSAGE        ERROR_PAGE_STR("Frame load failed")
#define WEBKITSTR_ERROR_PAGE_MESSAGE_TITLE        ERROR_PAGE_STR("Web page not available.")
#define WEBKITSTR_ERROR_PAGE_MESSAGE_TITLE_TEMP        ERROR_PAGE_STR("Web page temporarily unavailable.")
#define WEBKITSTR_ERROR_PAGE_MESSAGE_BEFORE_URL        ERROR_PAGE_STR("While trying to retrieve the web page")
#define WEBKITSTR_ERROR_PAGE_MESSAGE_AFTER_URL        ERROR_PAGE_STR("The following error was encountered.")
#define WEBKITSTR_ERROR_PAGE_MESSAGE        ERROR_PAGE_STR("Can't retrieve web page. ( web page might be temporarily down or moved to new web address )")
#define WEBKITSTR_ERROR_PAGE_SUGGESTIONS_HEADER        ERROR_PAGE_STR("The most likely cause is that")
#define WEBKITSTR_ERROR_PAGE_SUGGESTIONS1        ERROR_PAGE_STR("Network connection is not established normally.")
#define WEBKITSTR_ERROR_PAGE_SUGGESTIONS2        ERROR_PAGE_STR("Check this web page address.")
#define WEBKITSTR_ERROR_PAGE_SUGGESTIONS3        ERROR_PAGE_STR("Reload this web page later.")


typedef enum {
    EWK_SOUP_STATUS_CANCELLED = 1,
    EKW_SOUP_STATUS_CANT_RESOLVE,
    EWK_SOUP_STATUS_CANT_RESOLVE_PROXY,
    EWK_SOUP_STATUS_CANT_CONNECT,
    EWK_SOUP_STATUS_CANT_CONNECT_PROXY,
    EWK_SOUP_STATUS_SSL_FAILED,
    EWK_SOUP_STATUS_IO_ERROR,
    EWK_SOUP_STATUS_MALFORMED,
    EWK_SOUP_STATUS_TRY_AGAIN,
}EWK_SOUP_TRANSPORT_ERROR;

#define ERROR_PAGE_TAG_1 "<html>"\
"<head>"\
"<meta name='viewport' content='width=device-width, initial-scale=1.0, user-scalable=no'>"\
"<title>"
#define ERROR_PAGE_TAG_2 "</title>"\
"<style type=\"text/css\">"\
"body {"\
" background-color: #fff;"\
" margin: 0;"\
" padding: 0;"\
"}"\
"#Content {"\
"padding:15px;"\
"}"\
"#Box {"\
" background: #fff;"\
" width: 80%%;"\
" min-width: 150px;"\
" max-width: 750px;"\
" margin: auto;"\
" padding: 15px;"\
" border: 3px solid #eee;"\
" border-radius: 10px;"\
" word-wrap:break-word"\
"}"\
"#errorTitle {"\
"font-size:100%%;"\
"}"\
"#errorMsg {"\
"font-size:70%%;"\
"}"\
"</style>"\
"<script type=\"text/javascript\">"\
"function tryagain()"\
"{"\
" location.reload();"\
"}"\
"</script>"\
"</head>"\
"<body>"\
"<div id=\"Content\">"\
"<div id=\"errorTitle\">"\
"<p id=\"TitleText\"><strong>"
#define ERROR_PAGE_TAG_3 "</strong></p>"\
"</div>"\
"<div id=\"errorMsg\">"\
"<script type='text/javascript'>"\
"var s = "
#define ERROR_PAGE_TAG_4 ";"\
"var h = s.substring(s.indexOf(\"||\")+2, s.lastIndexOf(\"||\"));"\
"var failingUrl =  h.substring(0, h.lastIndexOf(\"||\"));"\
"document.write(\"<p style=word-break:break-all>"
#define ERROR_PAGE_TAG_5 "<br><a href=\"+failingUrl+ \"> \" + unescape(failingUrl) + \"</a></p>\");"\
"var errorDesc = h.substring(h.indexOf(\"||\")+2, h.length);"\
"document.write( \"<p>"
#define ERROR_PAGE_TAG_6 "<ul><li><strong>\"+unescape(errorDesc) +\"</strong></ul></br>\");"\
"var errorCause = s.substring(s.lastIndexOf(\"||\")+2, s.length);"\
"document.write(\""
#define ERROR_PAGE_TAG_7 "<ul>\"+unescape(errorCause) + \"</ul></p>\");"\
"</script>"\
"</div>"\
"<p align=center>"\
"<span style=\"COLOR:#4d4dff;FONT-SIZE:60%%\"><strong>TIZEN Browser <br></strong></span>"\
"<span style=\"COLOR:#7b7b7b;FONT-SIZE:60%%\">Copyright 2010-2012 Samsung Electronics Ltd.<br> All Rights Reserved</span>"\
"</p>"\
"</div>"\
"</body>"\
"</html>"

#define ERROR_PAGE_TAG_FOR_INNER_FRAME_1 "<html>"\
"<head>"\
"<title>"
#define ERROR_PAGE_TAG_FOR_INNER_FRAME_2 "</title>"\
"<style type=\"text/css\">"\
"#Box {"\
" background: #fff;"\
" width: 80%%;"\
" margin: auto;"\
" padding: 5px;"\
" border: 3px solid #eee;"\
" border-radius: 10px;"\
" word-wrap:break-word"\
"}"\
"</style>"\
"<script type=\"text/javascript\">"\
"function tryagain()"\
"{"\
" location.reload();"\
"}"\
"</script>"\
"</head>"\
"<body>"\
"<div id=\"Box\">"\
"<p>"
#define ERROR_PAGE_TAG_FOR_INNER_FRAME_3 "<strong>"\
"<form name=\"bl\">"\
"<input type=\"button\" value=\" Refresh \" onclick=\"javascript:tryagain()\" />"\
"</form>"\
"</div>"\
"</body>"\
"</html>"
#endif // ewk_errorpage_h

