#include "config.h"
#include "Reader.h"

#include "HTMLImageElement.h"
#include "HTMLLinkElement.h"
#include "HTMLNames.h"
#include "HitTestResult.h"
#include "Image.h"
#include "Logging.h"
#include "NodeList.h"
#include "RenderStyle.h"
#include "Text.h"

#include <sys/stat.h>

namespace WebCore {

#if defined(TIZEN_READER_LOG)
#define READER_SLOGD(args...) LOG(Reader, ##args)

// Log the information of pNode
void WCS_LOG_NODE_ID(Node* pNode)
{
    String strLog;
    if (pNode) {
        switch (pNode->nodeType()) {
        case Node::TEXT_NODE:
            strLog = "\tWCS_LOG_NODE_ID() TEXT_NODE - ";
            break;
        default:
            strLog = String::format("\tWCS_LOG_NODE_ID() %s - ", pNode->nodeName().utf8().data());
            break;
        }

        if (pNode->attributes()) {
            Attribute *att = 0;
            for (unsigned i = 0; i < pNode->attributes()->length(); i++) {
                att = pNode->attributes()->attributeItem(i);
                if (att->localName().string().upper() == "SRC"
                    || att->localName().string().upper() == "ID"
                    || att->localName().string().upper() == "NAME"
                    || att->localName().string().upper() == "HREF"
                    || att->localName().string().upper() == "CLASS"
                    || att->localName().string().upper() == "ALT") {
                    strLog.append(att->value().string());
                    break;
                }
            }
        } else {
            // if pNode has no attribute
            strLog.append(String::format("has no attributes"));
        }

        bool temp;
        LayoutRect rect = pNode->renderRect(&temp);
        strLog.append(String::format(" x:%d, y:%d, w:%d, h:%d\n", rect.x(), rect.y(), rect.width(), rect.height()));
    } else {
        strLog.append(String::format(" pNode[NULL]!\n"));
    }
    READER_SLOGD("%s", strLog.utf8().data());
    return ((void)0);
}
#else
#define READER_SLOGD(args...) ((void)0)
#define WCS_LOG_NODE_ID(args) ((void)0)
#endif // defined(TIZEN_READER_LOG)

#if defined(TIZEN_READER_LOG)
#define READER_TEST_LOG_DIRECTORY "./reader_test"
#define READER_TEST_LOG_FILENAME "./reader_test_log"
#define READER_HTML_DEBUG_FILENAME "./reader_html_debug.html"

void writeHtmlFile(const String& filename, const String& data)
{
    if (!filename.length() || !data.length())
        return ((void)0);
    READER_SLOGD("\tReaderLog::writeHtmlFile() - FILE name: %s\n", filename.utf8().data());
    FILE* pFile = 0;
    pFile = fopen(filename.utf8().data(), "a");
    if (pFile) {
        fwrite(data.utf8().data(), 1, data.length(), pFile);
        fclose(pFile);
        READER_SLOGD("\tReaderLog::writeHtmlFile() - FILE saved successfully\n");
    }
    return ((void)0);
}

// Read "reader.html" file for test
bool readHtmlFile(String& str)
{
    FILE* pFile = 0;
    long lSize = 0;
    pFile = fopen(READER_HTML_DEBUG_FILENAME, "r");
    if (pFile) {
        fseek(pFile, 0, SEEK_END);
        lSize = ftell(pFile);
        rewind(pFile);
        char* buf = (char*)malloc(sizeof(char)*lSize);
        if (!buf)
            return false;
        fread(buf, 1, lSize, pFile);
        str = String::format("%s", buf);
        free(buf);
        fclose(pFile);
        return true;
    }
    return false;
}
#endif // defined(TIZEN_READER_LOG)

Reader::Reader(void)
{
}

void Reader::setSize(unsigned width, unsigned height)
{
    m_viewWidth = width;
    m_viewHeight = height;

    READER_SLOGD("\tReaderLog::setSize() - width:%d, height:%d\n", m_viewWidth, m_viewHeight);
}

/**
 * makeHeadString of result Reader.html
 *
 * @param [out]  strHead    that will have header string of HTML page
 */
void Reader::makeHeadString(String &strHead)
{
    // Append HTML5 type head string
    strHead = "<!DOCTYPE HTML>\n"
"<html>\n"
"<head>\n"
"<meta content=\"charset=utf-8\" >\n"
"<meta name=\"viewport\" content=\"width=0, initial-scale=1.0, maximum-scale=2.0, minimum-scale=1.0, user-scalable=no, target-densitydpi=medium-dpi\">\n"
"<style type=\"text/css\">\n"
" h1 {font-size:25px;font-family: Georgia, Times, \"Times New Roman\";padding-top:10px;padding-bottom:0px;}\n"
" h2 {font-size:23px;font-family: Georgia, Times, \"Times New Roman\";padding-top:8px;padding-bottom:0px;}\n"
" h3 {font-size:21px;font-family: Georgia, Times, \"Times New Roman\";padding-top:8px;padding-bottom:0px;}\n"
" h4 {font-size:21px;font-family: Georgia, Times, \"Times New Roman\";padding-top:8px;padding-bottom:0px;}\n"
" h5 {font-size:20px;font-family: Georgia, Times, \"Times New Roman\";padding-top:7px;padding-bottom:0px;}\n"
" h6 {font-size:20px;font-family: Georgia, Times, \"Times New Roman\";padding-top:7px;padding-bottom:0px;}\n"
" p {font-family: Georgia, Times, \"Times New Roman\";font-size:20px;padding-top:7px;padding-bottom:0px;}\n"
" ul {font-family: Georgia, Times, \"Times New Roman\";font-size:large;padding-top:7px;padding-bottom:0px;}\n"
" ol {font-family: Georgia, Times, \"Times New Roman\";font-size:large;padding-top:7px;padding-bottom:0px;}\n"
" dl {font-family: Georgia, Times, \"Times New Roman\";font-size:large;padding-top:7px;padding-bottom:0px;}\n"
" img {padding-top:5px;padding-bottom:0px;width:90%;}\n"
" body {font-family: Georgia, Times, \"Times New Roman\";width:95%}\n";

    unsigned iMain = 0;
    unsigned maxCount = 0;
    for (size_t i = 0; i < m_vTextFontInfo.size(); ++i) {
        if (m_vTextFontInfo[i].uTextCount > maxCount) {
            iMain = i;
            maxCount = m_vTextFontInfo[i].uTextCount;
        }
    }

    for (size_t i = 0; i < m_vTextFontInfo.size(); ++i) {
        String strFontStyle = String::format(" span.articletext%u", (unsigned)i);

        if (m_vTextFontInfo[i].pStyle->fontSize() == m_vTextFontInfo[iMain].pStyle->fontSize())
            strFontStyle += " {font-size:large;font-family: Georgia, Times, \"Times New Roman\";";
        else if (m_vTextFontInfo[i].pStyle->fontSize() > m_vTextFontInfo[iMain].pStyle->fontSize())
            strFontStyle += " {font-size:x-large;font-family: Georgia, Times, \"Times New Roman\";"
                "padding-top:8px;padding-bottom:0px;";
        else
            strFontStyle += " {font-size:medium;font-family: Georgia, Times, \"Times New Roman\";";

        if (m_vTextFontInfo[i].pStyle->font().weight() > m_vTextFontInfo[iMain].pStyle->font().weight())
            strFontStyle += "font-weight:bold;";

        if (m_vTextFontInfo[i].pStyle->font().italic())
            strFontStyle += "font-style:italic;";

        strFontStyle += "}\n";

        strHead.append(strFontStyle);
    }
    strHead += "</style></head>\n";
}

bool Reader::extractArticle(Frame* frame, ReaderArticleResult& readerArticleResult,
    unsigned width, unsigned height)
{
    if (!frame) {
        READER_SLOGD("\tReaderLog::showArticle frame is NULL!\n");
        return false;
    }

    reset();

    Reader::setSize(width, height);
    String resultHtml;
#if defined(TIZEN_READER_HTML_DEBUG)
    if (!readHtmlFile(resultHtml)) {
    // if Reader is not on the html debug mode
    // (READER_HTML_DEBUG_FILENAME is not exist)
#endif
    READER_SLOGD("\tReaderLog::showArticle\n");

    if (!createHtmlWithArticle(frame)) {
        READER_SLOGD("\tReaderLog::showArticle() - !createHtmlWithArticle(node)\n");
        reset();
        return false;
    }

    makeHeadString(resultHtml);
    resultHtml += "<body>";

    if (m_titleStatus != TitleExist)
        resultHtml += "<h1>" + frame->document()->title() + "</h1>";

    resultHtml += String::adopt(m_html);
    resultHtml += "</body></html>";

    readerArticleResult.setHtml(resultHtml);
    readerArticleResult.setUrl(frame->document()->baseURI().string());

    reset();
#if !defined(TIZEN_READER_LOG)
    return true;
#elif !defined(TIZEN_READER_HTML_DEBUG)
    return writeLogFiles(pNode, resultHtml);
#else
    } else {
        // if Reader is on the html debug mode
        // (READER_HTML_DEBUG_FILENAME is exist)
        readerArticleResult.setHtml(resultHtml);
        readerArticleResult.setUrl(String("Reader test mode"));

        reset();
        return true;
    }
#endif
}

#if defined(TIZEN_READER_LOG)
bool Reader::writeLogFiles(Node* pNode, String& html)
{
    // check "./reader_Test" dir
    const String strDir = READER_TEST_LOG_DIRECTORY;
    if (mkdir((char*)strDir.utf8().data(), S_IRWXU | S_IRWXG | S_IRWXO)) {
        // failed to create dir
        READER_SLOGD("\tReaderLog::showArticle() - LOG - reader_test dir cannot be created\n");
    } else {
        // succeeded to create dir
        READER_SLOGD("\tReaderLog::showArticle() - LOG - reader_test dir created successfully\n");
        reset();
        return false;
    }

    String strFilename;
    static unsigned abnormalURLCount = 0;

    // baseURI's format is "http://...../..."
    // main URI is between "//" and "/"
    READER_SLOGD("\tReaderLog::showArticle() - LOG - reader_test dir created successfully\n");
    String strURL = pNode->baseURI().string();
    String strSeparator = "//";
    String strMainURL;
    Vector<String> vMainUrl;
    strURL.split(strSeparator, vMainUrl);

    if (vMainUrl.size() < 2) {
        READER_SLOGD("\tReaderLog::showArticle() - LOG - Failed to extract filename url:%s, abnormalURLCount:%u\n",
            strURL.utf8().data(), ++abnormalURLCount);
        strFilename = strDir + String::format("/abnormalFilename%u.html", abnormalURLCount);
    } else {
        strURL = vMainUrl[1];
        vMainUrl.clear();
        strURL.split('/', vMainUrl);
        strMainURL = vMainUrl[0];
        strFilename = String::format("%s/%s.html", strDir.utf8().data(), strMainURL.utf8().data());
        READER_SLOGD("\tReaderLog::showArticle() - LOG - Filename extracted successfully: %s\n", strFilename.utf8().data());
    }
    // log the whole html of Reader
    writeHtmlFile(strFilename, html);
    // log the result of current URL
    writeHtmlFile(READER_TEST_LOG_FILENAME,
        String::format("%s\t%s\tTRUE\n", strMainURL.utf8().data(), strURL.utf8().data()));
    return true;
}
#endif

/**
 * reset member variables
 * @param [in]  option          true if want to reset all the vectors, otherwise false
 */
void Reader::reset(ResetOptions option)
{
    READER_SLOGD("\tReaderLog::reset() - \n");

    // clear up every vector explicitly
    Vector<BoundaryInfo> swapVectorBoundary;
    Vector<UChar> swapVectorHtml;
    Vector<ContentsTextFontInfo> swapVectorFont;
    swapVectorHtml.swap(m_html);
    swapVectorBoundary.swap(m_vBoundary);
    if (option == ResetAll) {
        swapVectorFont.swap(m_vTextFontInfo);
        m_titleStatus = TitleUnknown;
    }
}

unsigned Reader::currentNormalTextLength()
{
    unsigned count = 0;
    for (size_t i = 0; i < m_vBoundary.size(); i++)
        count += m_vBoundary[i].normalTextNodesLength;
    READER_SLOGD("\tReaderLog::currentNormalTextLength() - %u\n", count);
    return count;
}

#define READER_SIMILAR_BOUNDARY_WIDTH_THRESHOLD 50

/**
 * Getting nearest parent that is container like div, article, span, body
 *
 * @param [in]  pNode       start node
 *
 * @return parent container
 */
Node* Reader::ContentsTextAnalysor::getBoundaryNode(Node* pNode)
{
    if (!pNode)
        return 0;

    Node* lastDiv = 0;

    for (Node* currentNode = pNode; currentNode; currentNode = currentNode->parentNode()) {
        Node* parent = currentNode->parentNode();
        IntRect currentRect = ContentsTextAnalysor::getNodeRect(currentNode);
        IntRect parentRect = ContentsTextAnalysor::getNodeRect(parent);

        if (currentNode->hasTagName(HTMLNames::divTag)) {
            if (parent) {
                // if parent node's width is same to current node's
                // then go to the parent node
                // else return current node(current node is the boundary node)
                if (currentRect.width() < parentRect.width() - READER_SIMILAR_BOUNDARY_WIDTH_THRESHOLD)
                    return currentNode;

                // set lastDiv and go to the parent
                // lastDiv is used if another parent boundary is not found
                lastDiv = currentNode;
            } else {
                // if parent node is null,
                //
                // but every nodes inside a body has its' own parent
                // so unused.
                return currentNode;
            }
        } else if (currentNode->hasTagName(HTMLNames::articleTag) || currentNode->hasTagName(HTMLNames::bodyTag)) {
            // if current node is article or body
            // then return it
            return currentNode;
        } else if (lastDiv) {
            // if lastDiv node is already found,
            if (currentRect.width() < parentRect.width() - READER_SIMILAR_BOUNDARY_WIDTH_THRESHOLD) {
                // tags except <div>, <body>, <article> can not be the boundary
                // because if the structure is <table width=500><tr width=500><td width=200><div width=200>
                // current node can be td
                // then break at td and return lastDiv
                return lastDiv;
            }
        }
    }

    return 0;
}

/**
 * Removing specified tags from node.
 *
 * @param [in]  node    from which tags will be removed
 * @param [in]  name    of tags to remove
 */
void Reader::removeTagsFromNode(PassRefPtr<Node> node, const QualifiedName &tagName)
{
    READER_SLOGD("\tReaderLog::removeTagsFromNode tagname %s\n", tagName.localName().string().utf8().data());
    RefPtr<NodeList> nodeList = node->getElementsByTagName(tagName.localName());
    Node* tNode;
    ExceptionCode ec;
    READER_SLOGD("\tReaderLog::removeTagsFromNode number of scripts %d\n", nodeList->length());
    if (nodeList) {
        int nodeListLength = nodeList->length();
        for (int i = 0, p = 0 ; i < nodeListLength ; ++i) {
            READER_SLOGD("\tReaderLog::removeTagsFromNode removing script %d %d\n", i, nodeList->length());
            tNode = nodeList->item(p);
            READER_SLOGD("\tReaderLog::removeTagsFromNode removing script 2\n");
            if (tNode)
                tNode->remove(ec); // while removing node somehow node list's length is decreased
            else
                ++p;
            READER_SLOGD("\tReaderLog::removeTagsFromNode removing script 3\n");
        }
    }
}

#define READER_VISIBLE_NODE_WIDTH_MINIMAL_RATIO_PER_TOPRECT 3

/**
 * Preparing node for further analysis - cloning, remove unnecessary tags
 *
 * @param [in]  frame      main frame of the contents
 *
 * @return true if specified node contains article, false otherwise
 */
bool Reader::createHtmlWithArticle(Frame* frame)
{
    if (!frame)
        return false;

    // virtual parent boundary
    BoundaryInfo boundary;
    boundary.posInHtmlStart = 0;

    ContentsTextAnalysor::analyzeContents((Node*)(frame->document()->body()), m_vTextFontInfo);
    if (!m_vTextFontInfo.size())
        return false;

    int articleFontIndex = 0;
    for (unsigned int index = 1; index < m_vTextFontInfo.size(); ++index) {
        // select best candidate font by text count of each font
        if (m_vTextFontInfo[articleFontIndex].uTextCount < m_vTextFontInfo[index].uTextCount)
            articleFontIndex = index;
    }

    Vector<UChar> longestHtmlResult;
    bool articleFound = false;
    Node* boundaryNode[ContentsTextFontInfo::s_uCandidateMax] = {0};
    unsigned int boundaryNodeCount = 0;
    for (unsigned int index = 0; index < m_vTextFontInfo[articleFontIndex].uCandidateCount; ++index) {
        // soft reset vectors except font info vector
        reset(ResetPartially);

        // append root boundary
        m_vBoundary.append(boundary);

        Node* boundaryNodeTemp = ContentsTextAnalysor::getBoundaryNode(m_vTextFontInfo[articleFontIndex].pCandidateNodes[index]);
        bool isNewBoundary = true;

        if (!boundaryNodeTemp)
            continue;

        for (unsigned int i = 0; i < boundaryNodeCount; ++i) {
            if (boundaryNode[i] == boundaryNodeTemp) {
                // if boundaryNodeTemp is alreade analyzed, then we don't need to check it again
                isNewBoundary = false;
                break;
            }
        }

        // skip same boundary node analyzation
        if (!isNewBoundary)
            continue;

        // keep font boundary's rect
        m_articleFontRect = m_vTextFontInfo[articleFontIndex].rectRegion;

        boundaryNode[boundaryNodeCount] = boundaryNodeTemp;
        ++boundaryNodeCount;

        TagInfo emptyTag;
        stripAndScoreNode(boundaryNodeTemp, emptyTag);

        if (longestHtmlResult.size() < m_html.size()
            && m_vBoundary.last().calculateIfArticle(m_titleStatus)) {
            // select longest html among the candidates
            longestHtmlResult.swap(m_html);
            articleFound = true;
        }
    }

    m_html.swap(longestHtmlResult);
    return articleFound;
}

static void appendStartMarkup(Vector<UChar>& result, const Node*);
static void appendEndMarkup(Vector<UChar>& result, const Node*);
static void appendQuotedURLAttributeValue(Vector<UChar>& result, const String& urlString);
static void appendAttributeValue(Vector<UChar>& result, const String& attr, bool escapeNBSP);


#define READER_VISIBLE_NODE_MINIMAL_WIDTH 10
#define READER_VISIBLE_NODE_MINIMAL_HEIGHT 5
#define READER_VISIBLE_NODE_MINIMAL_RATIO 100

#define READER_A_FLAG_IMAGE_VISIBLE_RATIO 2
#define READER_A_FLAG_IMAGE_VISIBLE_HEIGHT 130
#define READER_A_FLAG_IMAGE_PENDING_RATIO 4
#define READER_A_FLAG_IMAGE_PENDING_HEIGHT 100

#define READER_NOFLAG_VISIBLE_IMAGE_MINIMAL_WIDTH 160
#define READER_NOFLAG_VISIBLE_IMAGE_MINIMAL_HEIGHT 120
#define READER_NOFLAG_PENDING_IMAGE_MINIMAL_WIDTH 90
#define READER_NOFLAG_PENDING_IMAGE_MINIMAL_HEIGHT 50

#define READER_TEXT_WEIGHT_TAG_P_WITHOUT_LINK 2
#define READER_TEXT_PER_LINK_RATIO_MINIMAL 5

#define READER_TEXT_COUNT_THRESHOLD_IN_P_LIST 20
#define READER_TEXT_COUNT_THRESHOLD_IN_DIV_ONLYTEXT 20
#define READER_TEXT_COUNT_THRESHOLD_IN_DIV_PENDING_WITH_NORMALTEXT READER_TEXT_COUNT_THRESHOLD_IN_P_LIST
#define READER_TEXT_COUNT_THRESHOLD_IN_DIV_PENDING_WITH_LINKTEXT 60
#define READER_TEXT_COUNT_THRESHOLD_IN_DIV_FOR_ARTICLE 300
#define READER_TEXT_COUNT_THRESHOLD_TITLE_NOT_EXIST 50

#define READER_TOP_BOUNDARY_INDEX 1


inline bool Reader::ContentsTextAnalysor::isHiddenNode(Node* pNode)
{
    if (!pNode)
        return false;

    IntRect nodeRect = ContentsTextAnalysor::getNodeRect(pNode);
    RenderStyle* nodeStyle = pNode->renderStyle();
    if (nodeStyle) {
        // check visibility of this node
        // case for
        // 1. it has no width && height
        // 2. width or height is too much bigger
        // then shrink current node
        if (nodeStyle->display() == NONE
            || nodeStyle->visibility() == HIDDEN
            || nodeRect.x() < 0 || nodeRect.y() < 0
            || (!nodeRect.width() && !nodeRect.height())
            || (nodeRect.width() > 0 && nodeRect.width() * READER_VISIBLE_NODE_MINIMAL_RATIO < nodeRect.height())
            || (nodeRect.height() > 0 && nodeRect.height() * READER_VISIBLE_NODE_MINIMAL_RATIO < nodeRect.width())) {
            READER_SLOGD("\tReaderLog::isHiddenNode() - pNode is hiddenNode!\n");
            return true;
        }
    }
    return false;
}

inline bool Reader::ContentsTextAnalysor::isUnnecessaryNode(Node* pNode)
{
    if (!pNode)
        return false;

    if (pNode->hasTagName(HTMLNames::scriptTag)
        || pNode->hasTagName(HTMLNames::objectTag)
        || pNode->hasTagName(HTMLNames::embedTag)
        || pNode->hasTagName(HTMLNames::linkTag)
        || pNode->hasTagName(HTMLNames::styleTag)
        || pNode->hasTagName(HTMLNames::iframeTag)
        || pNode->hasTagName(HTMLNames::formTag)
        || pNode->hasTagName(HTMLNames::selectTag)
        || pNode->hasTagName(HTMLNames::labelTag)
        || pNode->hasTagName(HTMLNames::inputTag)
        || pNode->hasTagName(HTMLNames::htmlTag)
        || pNode->hasTagName(HTMLNames::noscriptTag)) {
        READER_SLOGD("\tReaderLog::isUnnecessaryNode() - pNode is unnecessary!\n");
        return true;
    }
    return false;
}

inline bool Reader::ContentsTextAnalysor::isHTagTypeNode(Node* pNode)
{
    if (!pNode)
        return false;

    if (pNode->hasTagName(HTMLNames::h1Tag)
        || pNode->hasTagName(HTMLNames::h2Tag)
        || pNode->hasTagName(HTMLNames::h3Tag)
        || pNode->hasTagName(HTMLNames::h4Tag)
        || pNode->hasTagName(HTMLNames::h5Tag)
        || pNode->hasTagName(HTMLNames::h6Tag)) {
        READER_SLOGD("\tReaderLog::isHTagTypeNode() - pNode is hType!\n");
        return true;
    }
    return false;
}

inline bool Reader::ContentsTextAnalysor::isListTypeNode(Node* pNode)
{
    if (!pNode)
        return false;

    if (pNode->hasTagName(HTMLNames::ulTag)
        || pNode->hasTagName(HTMLNames::olTag)
        || pNode->hasTagName(HTMLNames::dlTag)) {
        READER_SLOGD("\tReaderLog::isListTypeNode() - pNode is list type!\n");
        return true;
    }
    return false;
}

/**
 * @param[in] pNode         text node render style
 * @param[out] vTextFont    vector which is going to have categorized text font info
 * @return          if succeed to categorize then return categorized font index, otherwise return -1
 */
int Reader::ContentsTextAnalysor::categorizeRenderedFont(Node* pNode, Vector<ContentsTextFontInfo>& vTextFont)
{
    if (!pNode)
        return -1;

    const RenderStyle* renderStyle = pNode->renderStyle();
    const IntRect textRegion = getNodeRect(pNode);
    const unsigned textLength = (static_cast<Text *>(pNode))->data().stripWhiteSpace().length();

    if (!renderStyle || isHiddenNode(pNode) || isListTypeNode(pNode)
        || textLength < ContentsTextFontInfo::s_uCandidateMinimumTextLength)
        return -1;

    ContentsTextFontInfo fontInfo(renderStyle);
    fontInfo.uTextCount = textLength;
    fontInfo.rectRegion = textRegion;

    for (int iTextInfo = 0; (unsigned)iTextInfo < vTextFont.size(); ++iTextInfo) {
        if (fontInfo.pStyle->font() == vTextFont[iTextInfo].pStyle->font()) {
            // fontInfo is not a new font
            vTextFont[iTextInfo].uTextCount += fontInfo.uTextCount;
            vTextFont[iTextInfo].expandRegion(fontInfo.rectRegion);
            vTextFont[iTextInfo].appendCandidateNode(pNode);
            return iTextInfo;
        }
    }

    fontInfo.appendCandidateNode(pNode);
    // fontInfo is a new font
    vTextFont.append(fontInfo);
    return vTextFont.size();
}

int Reader::ContentsTextAnalysor::getCategorizedFontIndex(const RenderStyle* renderStyle,
    const Vector<ContentsTextFontInfo>& vTextFont)
{
    if (!renderStyle)
        return -1;

    for (int iTextInfo = 0; (unsigned)iTextInfo < vTextFont.size(); ++iTextInfo) {
        if (renderStyle->font() == vTextFont[iTextInfo].pStyle->font()) {
            // fontInfo is categorized already
            return iTextInfo;
        }
    }

    // failed to find the same font
    return -1;
}

/**
 * Analyze contents and build basic information to make an article
 *
 * @param [in] pNode        root node
 * @param[in] vTextFont     vector which has categorized text font info
 */
void Reader::ContentsTextAnalysor::analyzeContents(Node* pNode, Vector<ContentsTextFontInfo>& vTextFont)
{
    if (!pNode) {
        READER_SLOGD("pNode is null!\n");
        return;
    }

    if (isHiddenNode(pNode)) {
        READER_SLOGD("pNode is hidden!\n");
        WCS_LOG_NODE_ID(pNode);
        return;
    }

    if (pNode->nodeType() == Node::TEXT_NODE) {
        // categorize font info
        ContentsTextAnalysor::categorizeRenderedFont(pNode, vTextFont);
    }

    // go into the child nodes
    Node* node = pNode->firstChild(), *nextNode = 0;
    while (node) {
        nextNode = node->nextSibling();
        analyzeContents(node, vTextFont);
        node = nextNode;
    }
}

/**
 * Remove styles, and analyze node. Invoked recursively will pass all nodes.
 *
 * @param [in]  pNode       node to be analyzed
 * @param [in]  parentTag   ancestors' tag info
 *
 * @return  true if this node has visible content, it means that at least
 * one of children or node itself has visible content, false otherwise
 */
bool Reader::stripAndScoreNode(Node* pNode, TagInfo parentTag)
{
    if (!pNode) {
        READER_SLOGD("\tReaderLog::stripAndScoreNode() - pNode is null!\n");
        return false;
    }

    READER_SLOGD("\n\tReaderLog::stripAndScoreNode %s start\n", pNode->nodeName().utf8().data());
    if (ContentsTextAnalysor::isHiddenNode(pNode))
        return false;

    IntRect currentRect = ContentsTextAnalysor::getNodeRect(pNode);
    RenderStyle* currentNodeStyle = pNode->renderStyle();

    // Tag history of parent
    TagInfo currentTag;
    currentTag.uFlag = parentTag.uFlag;
    // need to append current tag
    bool needToAppendTag = false;
    bool needToAppendBRTagBeforeChild = false;
    bool needToAppendBRTagAfterChild = false;
    int nAppendedArticleTextIndex = -1;

    switch (pNode->nodeType()) {
    case Node::ELEMENT_NODE:
        {
            // check unnecessary tags -> return false
            if (ContentsTextAnalysor::isUnnecessaryNode(pNode)) {
                READER_SLOGD("\tReaderLog::stripAndScoreNode() - pNode is unnecessary!\n");
                return false;
            }

            HTMLElement* htmlElement = static_cast<WebCore::HTMLElement *>(pNode);

#if ENABLE(TIZEN_ELEMENT_CREATED_BY_PARSER_INFO_STORE)
            READER_SLOGD("\tReaderLog::html element checking for created by parser\n");
            if (!htmlElement->isCreatedByParser()) { // element was created by JS, and usually this content is not interesting
                                                      // it is frequently some addon, or comment under article
                READER_SLOGD("Element created by JS - omitted\n");
                return false;
            }
#endif

            READER_SLOGD("\tReaderLog::stripAndScoreNode element node\n");

            if (pNode->hasTagName(HTMLNames::divTag)
                || pNode->hasTagName(HTMLNames::articleTag)
                || pNode->hasTagName(HTMLNames::spanTag)) {
                if (currentRect.width() > 0
                    && currentRect.width() * READER_VISIBLE_NODE_WIDTH_MINIMAL_RATIO_PER_TOPRECT < m_articleFontRect.width()) {
                    READER_SLOGD("\tReaderLog::stripAndScoreNode() - pNode is unnecessary because of the ratio!\n");
                    return false;
                }
                // flag reset for new boundary
                currentTag.tagVisibility = TagBoundary;

                BoundaryInfo temp;
                temp.posInHtmlStart = m_html.size();
                temp.titleStatus = m_vBoundary.last().titleStatus;
                m_vBoundary.append(temp);
            } else if (pNode->hasTagName(HTMLNames::imgTag) && currentNodeStyle) {
                // if current img is available, then process image below of this switch statement
                needToAppendTag = true;
                BoundaryInfo& tempBoundary = m_vBoundary.last();
                if (currentTag.uFlag & FlagTagA) {
                    // image tag with A tag
                    if ((currentRect.width() * READER_A_FLAG_IMAGE_VISIBLE_RATIO > m_articleFontRect.width()
                            && currentRect.height() > READER_A_FLAG_IMAGE_VISIBLE_HEIGHT)
                        || (currentRect.height() * READER_A_FLAG_IMAGE_VISIBLE_RATIO > m_articleFontRect.width()
                            && currentRect.width() > READER_A_FLAG_IMAGE_VISIBLE_HEIGHT)) {
                        currentTag.tagVisibility = TagVisible;
                        ++tempBoundary.imageCount;
                        ++tempBoundary.visibleImageCount;
                    } else if (currentRect.width() * READER_A_FLAG_IMAGE_PENDING_RATIO > m_articleFontRect.width()
                        && currentRect.height() > READER_A_FLAG_IMAGE_PENDING_HEIGHT) {
                        currentTag.tagVisibility = TagAvailable;
                        ++tempBoundary.imageCount;
                    } else
                        currentTag.tagVisibility = TagInvisible;
                } else {
                    // image tag without A tag
                    if (currentRect.width() > READER_NOFLAG_VISIBLE_IMAGE_MINIMAL_WIDTH
                        && currentRect.height() > READER_NOFLAG_VISIBLE_IMAGE_MINIMAL_HEIGHT) {
                        currentTag.tagVisibility = TagVisible;
                        ++tempBoundary.imageCount;
                        ++tempBoundary.visibleImageCount;
                    } else if (currentRect.width() > READER_NOFLAG_PENDING_IMAGE_MINIMAL_WIDTH
                        && currentRect.height() > READER_NOFLAG_PENDING_IMAGE_MINIMAL_HEIGHT) {
                        currentTag.tagVisibility = TagAvailable;
                        ++tempBoundary.imageCount;
                    } else
                        currentTag.tagVisibility = TagInvisible;
                }
            } else if (pNode->hasTagName(HTMLNames::aTag)) {
                needToAppendTag = true;
                BoundaryInfo& tempBoundary = m_vBoundary.last();
                ++tempBoundary.linkNodesCount;
                currentTag.uFlag |= FlagTagA;
                currentTag.tagVisibility = TagDontcare;
            } else if (pNode->hasTagName(HTMLNames::tableTag)
                || pNode->hasTagName(HTMLNames::colgroupTag)
                || pNode->hasTagName(HTMLNames::colTag)
                || pNode->hasTagName(HTMLNames::theadTag)
                || pNode->hasTagName(HTMLNames::thTag)
                || pNode->hasTagName(HTMLNames::tbodyTag)
                || pNode->hasTagName(HTMLNames::tdTag)) {
                // return false;
                // TODO: Table tag is not handled yet, but will be handled soon
                // needToAppendTag = true;
                // BoundaryInfo &tempBoundary = m_vBoundary.last();
                // ++tempBoundary.linkNodesCount;
                // currentTag.uFlag |= FlagTagA;
                // currentTag.tagVisibility = TagDontcare;
            } else if (pNode->hasTagName(HTMLNames::trTag)) {
                // <br> after <tr>
                needToAppendBRTagAfterChild = true;
            } else if (ContentsTextAnalysor::isListTypeNode(pNode)) {
                needToAppendTag = true;
                currentTag.uFlag |= FlagTagList;
                currentTag.tagVisibility = TagDontcare;
            } else if (ContentsTextAnalysor::isHTagTypeNode(pNode)) {
                needToAppendTag = true;
                currentTag.uFlag |= FlagTagH;
                currentTag.tagVisibility = TagDontcare;
            } else if (pNode->hasTagName(HTMLNames::pTag)) {
                needToAppendTag = true;
                currentTag.uFlag |= FlagTagP;
                currentTag.tagVisibility = TagDontcare;
            } else if (pNode->hasTagName(HTMLNames::strongTag)
                || pNode->hasTagName(HTMLNames::bTag)) {
                currentTag.uFlag |= FlagTagStrong;
                currentTag.tagVisibility = TagDontcare;
            } else if (pNode->hasTagName(HTMLNames::brTag)) {
                needToAppendTag = true;
                // need to check continuous blank spaces(<br>, blank <p>)
                Node* nextNode = pNode->nextSibling();
                if (nextNode) {
                    switch (nextNode->nodeType()) {
                    case Node::ELEMENT_NODE:
                        // if next element node is <br> or <p>
                        // ex) <br><br> - no blank between <br> tags
                        if (nextNode->hasTagName(HTMLNames::brTag) || nextNode->hasTagName(HTMLNames::pTag)) {
                            READER_SLOGD("\tReaderLog::stripAndScoreNode() - <br><br or p> without blank, return.\n");
                            return true;
                        }
                        break;
                    case Node::TEXT_NODE: {
                        Node* nodeAfterNextNode = nextNode->nextSibling();
                        unsigned textLength = (static_cast<Text *>(nextNode))->data().stripWhiteSpace().length();
                        // if next node's text length is 0 and the next node is <br> or <p>
                        // ex) <br> <br> - blank text between <br> tags
                        if (!textLength
                            && nodeAfterNextNode
                            && (nodeAfterNextNode->hasTagName(HTMLNames::brTag) || nodeAfterNextNode->hasTagName(HTMLNames::pTag))) {
                            READER_SLOGD("\tReaderLog::stripAndScoreNode() - <br> <br or p> with blank, return.\n");
                            return true;
                        }
                        break;
                    }
                    default:
                        break;
                    }
                } else {
                    // if there's no next node then ignore <br>
                    READER_SLOGD("\tReaderLog::stripAndScoreNode() - <br> without next node, return.\n");
                    return true;
                }
                currentTag.tagVisibility = TagDontcare;
            } else {
                // Don't care about the others
                currentTag.tagVisibility = TagDontcare;
            }
        }
        break;
    case Node::ATTRIBUTE_NODE:
        return false;
        break;
    case Node::TEXT_NODE:
        {
            READER_SLOGD("\tReaderLog::stripAndScoreNode text node %s\n", (static_cast<Text *>(pNode))->wholeText().utf8().data());

            unsigned textLength = (static_cast<Text *>(pNode))->data().stripWhiteSpace().length();
            // skip empty text node
            if (textLength > 0 && currentNodeStyle) {
                needToAppendTag = true;
                BoundaryInfo& lastBoundary = m_vBoundary.last();

                if (lastBoundary.titleStatus == TitleUnknown) {
                    // Article's title is not found yet
                    if (currentNormalTextLength() < READER_TEXT_COUNT_THRESHOLD_TITLE_NOT_EXIST) {
                        if (currentTag.uFlag & FlagTagH) {
                            READER_SLOGD("\tReaderLog::stripAndScoreNode TITLE exist\n");
                            lastBoundary.titleStatus = TitleExist;
                        }
                    } else {
                        READER_SLOGD("\tReaderLog::stripAndScoreNode TITLE not exist\n");
                        lastBoundary.titleStatus = TitleNotExist;
                    }
                }

                if (currentTag.uFlag & FlagTagA)
                    lastBoundary.linkTextNodesLength += textLength;
                else
                    lastBoundary.normalTextNodesLength += textLength;

                // categorize font info
                nAppendedArticleTextIndex = ContentsTextAnalysor::getCategorizedFontIndex(currentNodeStyle, m_vTextFontInfo);
                READER_SLOGD("\tReaderLog::stripAndScoreNode - <text> open\n");

                currentTag.tagVisibility = TagAvailable;
            } else {
                // it means that text node has zero length, or contains only white spaces.
                // in this case omit this node
                READER_SLOGD("Text node removed because of zero visible characters\n");
                return false;
            }
        }
        break;
    default:
        READER_SLOGD("\tReader::stripAndScoreNode unhandled node type\n");
    }
    READER_SLOGD("AFTER\n");

    if (currentTag.tagVisibility == TagInvisible) {
        READER_SLOGD("\tReaderLog::stripAndScoreNode - TagInvisible and return\n");
        return false;
    }

    // store current visible and pending nodes count
    BoundaryInfo oldBoundary(m_vBoundary.last());

    BoundaryInfo& currentBoundary = m_vBoundary.last();

    // store the start position in HTML
    currentTag.posInHtmlStart = m_html.size();

    // write current tag in HTML string
    if (needToAppendBRTagBeforeChild)
        append(m_html, "<br>");

    if (needToAppendTag) {
        if (nAppendedArticleTextIndex >= 0) {
            String articleTextTag = String::format("<span class=\"articletext%d\">", nAppendedArticleTextIndex);
            append(m_html, articleTextTag.utf8().data());
        }

        // img tag string is appended in processImageNode()
        if (!pNode->hasTagName(HTMLNames::imgTag))
            appendStartMarkup(m_html, pNode);
        else
            processImageNode(pNode);
    }

    // go into the child nodes
    Node* childNode = pNode->firstChild();
    while (childNode) {
        IntRect childRect = ContentsTextAnalysor::getNodeRect(childNode);
        if (childNode->nodeType() == Node::ELEMENT_NODE
            || (childRect.x() < m_articleFontRect.maxX() && childRect.y() < m_articleFontRect.maxY()))
            stripAndScoreNode(childNode, currentTag);
        childNode = childNode->nextSibling();
    }

    // end up current tag in HTML string
    if (needToAppendBRTagAfterChild)
        append(m_html, "<br>");
    if (needToAppendTag) {
        if (nAppendedArticleTextIndex >= 0)
            append(m_html, "</span>");
        appendEndMarkup(m_html, pNode);
    }

    // store the end position in HTML
    currentTag.posInHtmlEnd = m_html.size();

    switch (currentTag.tagVisibility) {
    case TagVisible:
    case TagAvailable:
        break;
    case TagPending:
        // Future work: If we have some tags to be pended, handle them in here.
        break;
    case TagInvisible: // unused
        return false;
        break;
    case TagBoundary: {
        // store current boundary temporarily
        BoundaryInfo tempBoundary(currentBoundary);

        // remove current boundary from vector
        m_vBoundary.removeLast();
        BoundaryInfo& parentBoundary = m_vBoundary.last();
        if (tempBoundary.imageCount > 0) {
            // DIV has Image nodes
            if (!tempBoundary.visibleImageCount) {
                // pending images only
                if (tempBoundary.linkTextNodesLength * READER_TEXT_PER_LINK_RATIO_MINIMAL > tempBoundary.normalTextNodesLength
                    || (tempBoundary.linkTextNodesLength > 0
                        && tempBoundary.normalTextNodesLength < READER_TEXT_COUNT_THRESHOLD_IN_DIV_PENDING_WITH_LINKTEXT)
                    || (tempBoundary.linkTextNodesLength == 0
                        && tempBoundary.normalTextNodesLength > 0
                        && tempBoundary.normalTextNodesLength < READER_TEXT_COUNT_THRESHOLD_IN_DIV_PENDING_WITH_NORMALTEXT)) {
                    // with much link text
                    // because of "link text length * READER_TEXT_PER_LINK_RATIO_MINIMAL > normal text length",
                    // link text is not 0 here.
                    READER_SLOGD("\tReader::shrinkInHtml BOUNDARY 2\n");
                    WCS_LOG_NODE_ID(pNode);
                    shrinkInHtml(tempBoundary);
                    return false;
                }
            }
        } else {
            // texts only
            if (tempBoundary.linkTextNodesLength > 0) {
                // with link text
                if (tempBoundary.linkTextNodesLength * READER_TEXT_PER_LINK_RATIO_MINIMAL > tempBoundary.normalTextNodesLength
                    || tempBoundary.normalTextNodesLength < READER_TEXT_COUNT_THRESHOLD_IN_DIV_ONLYTEXT) {
                    // with much link text
                    READER_SLOGD("\tReader::shrinkInHtml BOUNDARY 3\n");
                    WCS_LOG_NODE_ID(pNode);
                    shrinkInHtml(tempBoundary);
                    return false;
                }
            } else {
                // without link text
                if (!pNode->hasTagName(HTMLNames::spanTag)
                    && tempBoundary.normalTextNodesLength < READER_TEXT_COUNT_THRESHOLD_IN_DIV_ONLYTEXT) {
                    // if pNode is not <span> and but text length is less than threshold
                    READER_SLOGD("\tReader::shrinkInHtml BOUNDARY 4\n");
                    WCS_LOG_NODE_ID(pNode);
                    shrinkInHtml(tempBoundary);
                    return false;
                }
            }
        }

        // shrink process is done,
        // now add attributes to the parent node
        parentBoundary.normalTextNodesLength += tempBoundary.normalTextNodesLength;
        parentBoundary.linkNodesCount += tempBoundary.linkNodesCount;
        parentBoundary.linkTextNodesLength += tempBoundary.linkTextNodesLength;
        parentBoundary.imageCount += tempBoundary.imageCount;
        parentBoundary.visibleImageCount += tempBoundary.visibleImageCount;
        if (parentBoundary.titleStatus == TitleUnknown && tempBoundary.titleStatus != TitleUnknown)
            parentBoundary.titleStatus = tempBoundary.titleStatus;
    }
    case TagDontcare:
    {
        unsigned childNormalTextLength = currentBoundary.normalTextNodesLength - oldBoundary.normalTextNodesLength;
        unsigned childLinkTextLength = currentBoundary.linkTextNodesLength - oldBoundary.linkTextNodesLength;
        unsigned childLinkNodesCount = currentBoundary.linkNodesCount - oldBoundary.linkNodesCount;
        unsigned childVisibleImageCount = currentBoundary.visibleImageCount - oldBoundary.visibleImageCount;

        bool needShrink = false;

        if (ContentsTextAnalysor::isListTypeNode(pNode)) {
            // TagList case(ul, ol, dl) -> AD
            if (childVisibleImageCount == 0
                && (childLinkNodesCount > 0 || childNormalTextLength < READER_TEXT_COUNT_THRESHOLD_IN_P_LIST)) {
                READER_SLOGD("\tReader::shrinkInHtml LIST tag child info: TEXT[%u] LinkTEXT[%u] LinkNODE[%u] IMG[%u]\n",
                    childNormalTextLength, childLinkTextLength, childLinkNodesCount, childVisibleImageCount);
                needShrink = true;
            }
        } else if (pNode->hasTagName(HTMLNames::tableTag)) {
            // TagList case(table) -> AD
            if (childVisibleImageCount == 0
                && (childLinkTextLength * READER_TEXT_PER_LINK_RATIO_MINIMAL > childNormalTextLength
                    || childNormalTextLength < READER_TEXT_COUNT_THRESHOLD_IN_DIV_ONLYTEXT)) {
                READER_SLOGD("\tReader::shrinkInHtml TABLE tag child info: TEXT[%u] LinkTEXT[%u] LinkNODE[%u] IMG[%u]\n",
                    childNormalTextLength, childLinkTextLength, childLinkNodesCount, childVisibleImageCount);
                needShrink = true;
            }
        } else if ((pNode->hasTagName(HTMLNames::aTag)
                || pNode->hasTagName(HTMLNames::pTag)
                || ContentsTextAnalysor::isHTagTypeNode(pNode))
            && !(childLinkTextLength + childVisibleImageCount + childNormalTextLength)) {
            READER_SLOGD("\tReader::shrinkInHtml H or P tags child info: TEXT[%u] LinkTEXT[%u] LinkNODE[%u] IMG[%u]\n",
                childNormalTextLength, childLinkTextLength, childLinkNodesCount, childVisibleImageCount);
            needShrink = true;
        }

        if (needShrink) {
            READER_SLOGD("\n\tReader::shrinkInHtml TAG 1\n");
            WCS_LOG_NODE_ID(pNode);
            shrinkInHtml(currentTag);
            currentBoundary.normalTextNodesLength = oldBoundary.normalTextNodesLength;
            currentBoundary.linkTextNodesLength = oldBoundary.linkTextNodesLength;
            currentBoundary.linkNodesCount = oldBoundary.linkNodesCount;
            currentBoundary.visibleImageCount = oldBoundary.visibleImageCount;
            return false;
        }
        break;
    }
    } // end of switch (currentTag.tagVisibility)

    return true;
}

/**
 * Get node's available rect information
 * sometimes there are some differences between getRect() and renderRect()
 *
 * @param [in]  pNode    target node
 *
 * @return pNode's available rect info
 */
IntRect Reader::ContentsTextAnalysor::getNodeRect(Node* pNode)
{
    if (!pNode)
        return IntRect();

    bool bTemp;
    IntRect getRect = pNode->getRect();
    IntRect renderedRect = pNode->renderRect(&bTemp);

    if (getRect.width() >= renderedRect.width())
        return getRect;
    return renderedRect;
}

/**
 * shrink boundary in html string
 *
 * @param [in]  boundary    boundary need to be shrunk
 */
void Reader::shrinkInHtml(BoundaryInfo &boundary)
{
    READER_SLOGD("\tReader::shrinkInHtml BOUNDARY from %u, html size: %u\n", boundary.posInHtmlStart, m_html.size());
    m_html.shrink(boundary.posInHtmlStart);
}

/**
 * shrink tag in html string
 *
 * @param [in]  tag     tag need to be shrunk
 */
void Reader::shrinkInHtml(TagInfo &tag)
{
    READER_SLOGD("\tReader::shrinkInHtml TAG from %u, html size: %u\n", tag.posInHtmlStart, m_html.size());
    m_html.shrink(tag.posInHtmlStart);
}

/**
 * Processing image node to fit it to reader's size
 *
 * @param [in]  node    image Node to process
 */
void Reader::processImageNode(Node* node)
{
    READER_SLOGD("\n");

    const Element* el = static_cast<const Element*>(node);
    NamedNodeMap* attrs = el->attributes();
    if (attrs) {
        // write image tag append tag start
        append(m_html, "<img src=");

        unsigned length = attrs->length();
        bool documentIsHTML = el->document()->isHTMLDocument();
        for (unsigned int i = 0; i < length; i++) {
            Attribute* attr = attrs->attributeItem(i);
            // Omit style and class attributes
            if ((attr->name() == HTMLNames::styleAttr || attr->name() == HTMLNames::classAttr) && el->isHTMLElement()) // && (annotate || convert))
                continue;

            if (attr->name().localName().string().lower() == "src") {
                if (el->isURLAttribute(attr)) {
                    // append URL
                    appendQuotedURLAttributeValue(m_html, attr->value().string());
                } else {
                    m_html.append('\"');
                    appendAttributeValue(m_html, attr->value(), documentIsHTML);
                    m_html.append('\"');
                }
                break;
            }
        }
        // set current image node's width to 95% of page
        append(m_html, "><br>");
    }
}

Reader::TagInfo::TagInfo() : posInHtmlStart(0), posInHtmlEnd(0), uFlag(0), tagVisibility(TagDontcare)
{
}

Reader::BoundaryInfo::BoundaryInfo()
{
    this->reset();
}

void Reader::BoundaryInfo::reset()
{
    normalTextNodesLength = 0;
    linkNodesCount = 0;
    linkTextNodesLength = 0;
    imageCount = 0;
    visibleImageCount = 0;
    posInHtmlStart = 0;
    posInHtmlEnd = 0;
    titleStatus = TitleUnknown;
}

bool Reader::BoundaryInfo::calculateIfArticle(TitleStatus& titleStatusResult)
{
    READER_SLOGD("==============Analysing results=================\n");
    READER_SLOGD("Text nodes text length:\t\t%d\n", normalTextNodesLength);
    READER_SLOGD("Number of text links nodes:\t%d\n", linkNodesCount);
    READER_SLOGD("Text links text length:\t\t%d\n", linkTextNodesLength);

    bool isArticle = ((normalTextNodesLength > linkTextNodesLength) // *TEXT_LENGTH_TO_LINKS_LENGTH_MIN_RATIO)
            && (normalTextNodesLength > READER_TEXT_COUNT_THRESHOLD_IN_DIV_FOR_ARTICLE));
    titleStatusResult = titleStatus;
    READER_SLOGD("Current logic says that this IS ");
    if (!isArticle)
        READER_SLOGD("NOT ");
    READER_SLOGD("an article\n");
    READER_SLOGD("=================================================\n");
    return isArticle;
}

Reader::ContentsTextFontInfo::ContentsTextFontInfo(const RenderStyle* pRenderStyle)
: uTextCount(0), pStyle(pRenderStyle), uCandidateCount(0)
{
    for (unsigned u = 0; u < s_uCandidateMax; ++u)
        pCandidateNodes[u] = 0;
}

Reader::ContentsTextFontInfo::ContentsTextFontInfo(const ContentsTextFontInfo& other)
: uTextCount(other.uTextCount), pStyle(other.pStyle), rectRegion(other.rectRegion),
    uCandidateCount(other.uCandidateCount)
{
    for (unsigned u = 0; u < s_uCandidateMax; ++u)
        pCandidateNodes[u] = other.pCandidateNodes[u];
}

Reader::ContentsTextFontInfo& Reader::ContentsTextFontInfo::operator =(const Reader::ContentsTextFontInfo& other)
{
    uTextCount = other.uTextCount;
    rectRegion = other.rectRegion;
    uCandidateCount = other.uCandidateCount;
    pStyle = other.pStyle;
    for (unsigned u = 0; u < s_uCandidateMax; ++u)
        pCandidateNodes[u] = other.pCandidateNodes[u];
    return *this;
}

void Reader::ContentsTextFontInfo::expandRegion(const IntRect& newRegion)
{
    // expand left edge
    if (rectRegion.x() > newRegion.x())
        rectRegion.shiftXEdgeTo(newRegion.x());

    // expand top edge
    if (rectRegion.y() > newRegion.y())
        rectRegion.shiftYEdgeTo(newRegion.y());

    // expand right edge
    if (rectRegion.maxX() < newRegion.maxX())
        rectRegion.shiftMaxXEdgeTo(newRegion.maxX());

    // expand bottom edge
    if (rectRegion.maxY() < newRegion.maxY())
        rectRegion.shiftMaxYEdgeTo(newRegion.maxY());
}

/**
 * @param[in] candidateNode     Node to be appended as a candidate Node
 * @return          if succeed to append then return the appended index categorize
 *                  then return categorized font index, otherwise return -1
 */
int Reader::ContentsTextFontInfo::appendCandidateNode(Node* candidateNode)
{
    if (!candidateNode)
        return -1;

    const unsigned int appendedTextLength = (static_cast<Text *>(candidateNode))->data().stripWhiteSpace().length();
    // if appendedTextLength is shorter than threshold, return -1
    if (appendedTextLength < s_uCandidateMinimumTextLength)
        return -1;

    // if candidate buffer is not full,
    // then just append pNode to candidate buffer
    if (uCandidateCount < s_uCandidateMax) {
        pCandidateNodes[uCandidateCount] = candidateNode;
        ++uCandidateCount;
        return uCandidateCount - 1;
    }

    // find candidate node index which has shortest text length
    int shortestCandidateIndex = 0;
    unsigned int shortestTextLength =
        (static_cast<Text *>(pCandidateNodes[shortestCandidateIndex]))->data().stripWhiteSpace().length();
    for (unsigned u = 1; u < uCandidateCount; ++u) {
        unsigned int candidateTextLength =
            (static_cast<Text *>(pCandidateNodes[u]))->data().stripWhiteSpace().length();
        if (candidateTextLength <= shortestTextLength) {
            shortestCandidateIndex = u;
            shortestTextLength = candidateTextLength;
        }
    }

    // if text length of pNode is shorter than shortest length of candidate nodes,
    // then we don't need to replace it
    if (shortestTextLength > appendedTextLength)
        return -1;

    pCandidateNodes[shortestCandidateIndex] = candidateNode;
    return shortestCandidateIndex;
}

////////////////////////////////////////////////////////////////////////
// Below code was copied from markup.cpp because of static functions and modified
static inline bool doesHTMLForbidEndTag(const Node *node)
{
    if (node->isHTMLElement()) {
        const HTMLElement* htmlElt = static_cast<const HTMLElement*>(node);
#if !ENABLE(TIZEN_FIX_PROBLEM_UPVERSION_R71288)
        return htmlElt->ieForbidsInsertHTML();
#endif
    }
    return false;
}

// Rules of self-closure
// 1. No elements in HTML documents use the self-closing syntax.
// 2. Elements w/ children never self-close because they use a separate end tag.
// 3. HTML elements which do not have a "forbidden" end tag will close with a separate end tag.
// 4. Other elements self-close.
static inline bool shouldSelfClose(const Node *node)
{
    if (node->document()->isHTMLDocument())
        return false;
    if (node->hasChildNodes())
        return false;
    if (node->isHTMLElement() && !doesHTMLForbidEndTag(node))
        return false;
    return true;
}

static inline pair<const UChar*, size_t> ucharRange(const Node *node)
{
    String str = node->nodeValue();
    const UChar* characters = str.characters();
    size_t length = str.length();

    return std::make_pair(characters, length);
}

static inline void appendUCharRange(Vector<UChar>& result, const pair<const UChar*, size_t> range)
{
    result.append(range.first, range.second);
}

static void appendEscapedContent(Vector<UChar>& result, pair<const UChar*, size_t> range, bool escapeNBSP)
{
    const UChar* uchars = range.first;
    unsigned len = range.second;
    unsigned lastCopiedFrom = 0;

    DEFINE_STATIC_LOCAL(const String, ampEntity, ("&amp;"));
    DEFINE_STATIC_LOCAL(const String, gtEntity, ("&gt;"));
    DEFINE_STATIC_LOCAL(const String, ltEntity, ("&lt;"));
    DEFINE_STATIC_LOCAL(const String, nbspEntity, ("&nbsp;"));

    for (unsigned i = 0; i < len; ++i) {
        UChar c = uchars[i];
        switch (c) {
        case '&':
            result.append(uchars + lastCopiedFrom, i - lastCopiedFrom);
            append(result, ampEntity);
            lastCopiedFrom = i + 1;
            break;
        case '<':
            result.append(uchars + lastCopiedFrom, i - lastCopiedFrom);
            append(result, ltEntity);
            lastCopiedFrom = i + 1;
            break;
        case '>':
            result.append(uchars + lastCopiedFrom, i - lastCopiedFrom);
            append(result, gtEntity);
            lastCopiedFrom = i + 1;
            break;
        case noBreakSpace:
            if (escapeNBSP) {
                result.append(uchars + lastCopiedFrom, i - lastCopiedFrom);
                append(result, nbspEntity);
                lastCopiedFrom = i + 1;
            }
            break;
        }
    }

    result.append(uchars + lastCopiedFrom, len - lastCopiedFrom);
}

static void appendAttributeValue(Vector<UChar>& result, const String& attr, bool escapeNBSP)
{
    const UChar* uchars = attr.characters();
    unsigned len = attr.length();
    unsigned lastCopiedFrom = 0;

    DEFINE_STATIC_LOCAL(const String, ampEntity, ("&amp;"));
    DEFINE_STATIC_LOCAL(const String, gtEntity, ("&gt;"));
    DEFINE_STATIC_LOCAL(const String, ltEntity, ("&lt;"));
    DEFINE_STATIC_LOCAL(const String, quotEntity, ("&quot;"));
    DEFINE_STATIC_LOCAL(const String, nbspEntity, ("&nbsp;"));

    for (unsigned i = 0; i < len; ++i) {
        UChar c = uchars[i];
        switch (c) {
        case '&':
            result.append(uchars + lastCopiedFrom, i - lastCopiedFrom);
            append(result, ampEntity);
            lastCopiedFrom = i + 1;
            break;
        case '<':
            result.append(uchars + lastCopiedFrom, i - lastCopiedFrom);
            append(result, ltEntity);
            lastCopiedFrom = i + 1;
            break;
        case '>':
            result.append(uchars + lastCopiedFrom, i - lastCopiedFrom);
            append(result, gtEntity);
            lastCopiedFrom = i + 1;
            break;
        case '"':
            result.append(uchars + lastCopiedFrom, i - lastCopiedFrom);
            append(result, quotEntity);
            lastCopiedFrom = i + 1;
            break;
        case noBreakSpace:
            if (escapeNBSP) {
                result.append(uchars + lastCopiedFrom, i - lastCopiedFrom);
                append(result, nbspEntity);
                lastCopiedFrom = i + 1;
            }
            break;
        }
    }

    result.append(uchars + lastCopiedFrom, len - lastCopiedFrom);
}

static void appendQuotedURLAttributeValue(Vector<UChar>& result, const String& urlString)
{
    UChar quoteChar = '\"';
    String strippedURLString = urlString.stripWhiteSpace();
    if (protocolIsJavaScript(strippedURLString)) {
        // minimal escaping for javascript urls
        if (strippedURLString.contains('"')) {
            if (strippedURLString.contains('\''))
                strippedURLString.replace('\"', "&quot;");
            else
                quoteChar = '\'';
        }
        result.append(quoteChar);
        append(result, strippedURLString);
        result.append(quoteChar);
        return;
    }

    // FIXME: This does not fully match other browsers. Firefox percent-escapes non-ASCII characters for innerHTML.
    result.append(quoteChar);
    appendAttributeValue(result, urlString, false);
    result.append(quoteChar);
}

static void appendStartMarkup(Vector<UChar>& result, const Node* node)
{
    bool documentIsHTML = node->document()->isHTMLDocument();
    switch (node->nodeType()) {
    case Node::TEXT_NODE: {
        if (Node* parent = node->parentNode()) {
            if (parent->hasTagName(HTMLNames::scriptTag)
                || parent->hasTagName(HTMLNames::styleTag)
                || parent->hasTagName(HTMLNames::xmpTag)) {
                appendUCharRange(result, ucharRange(node));
                break;
            }
            if (parent->hasTagName(HTMLNames::textareaTag)) {
                appendEscapedContent(result, ucharRange(node), documentIsHTML);
                break;
            }
        }

        appendEscapedContent(result, ucharRange(node), documentIsHTML);
        break;
    }
    case Node::ELEMENT_NODE: {
        result.append('<');
        const Element* el = static_cast<const Element*>(node);
        // bool convert = convertBlocksToInlines && isBlock(const_cast<Node*>(node));
        if (el->hasTagName(HTMLNames::divTag)) // change div tags to paragraphs
            append(result, HTMLNames::pTag.toString());
        else
            append(result, el->nodeNamePreservingCase());

        NamedNodeMap* attrs = el->attributes();
        if (attrs) {
            unsigned length = attrs->length();
            // if (!documentIsHTML && namespaces && shouldAddNamespaceElem(el))
            //    appendNamespace(result, el->prefix(), el->namespaceURI(), *namespaces);

            for (unsigned int i = 0; i < length; i++) {
                Attribute* attr = attrs->attributeItem(i);
                // Omit style and class attributes
                if ((attr->name() == HTMLNames::styleAttr || attr->name() == HTMLNames::classAttr) && el->isHTMLElement()) // && (annotate || convert))
                    continue;
                result.append(' ');

                if (documentIsHTML)
                    append(result, attr->name().localName());
                else
                    append(result, attr->name().toString());
                result.append('=');

                if (el->isURLAttribute(attr)) {
                    // We don't want to complete file:/// URLs because it may contain sensitive information
                    // about the user's system.

                    // if (absoluteURLs == AbsoluteURLs && !node->document()->url().isLocalFile())
                    //    appendQuotedURLAttributeValue(result, node->document()->completeURL(attr->value()).string());
                    // else
                        appendQuotedURLAttributeValue(result, attr->value().string());
                } else {
                    result.append('\"');
                    appendAttributeValue(result, attr->value(), documentIsHTML);
                    result.append('\"');
                }

                // if (!documentIsHTML && namespaces && shouldAddNamespaceAttr(attr, *namespaces))
                //    appendNamespace(result, attr->prefix(), attr->namespaceURI(), *namespaces);
            }
            if (shouldSelfClose(el)) {
                if (el->isHTMLElement())
                    result.append(' '); // XHTML 1.0 <-> HTML compatibility.
                result.append('/');
            }
        }
        result.append('>');
        break;
    }
     case Node::PROCESSING_INSTRUCTION_NODE:
     // below codes are not used, but commented for future use.
/*            // FIXME: PI data is not escaped, but XMLSerializer (and possibly other callers) this should raise an exception if it includes "?>".
        const ProcessingInstruction* n = static_cast<const ProcessingInstruction*>(node);
        append(result, "<?");
        append(result, n->target());
        append(result, " ");
        append(result, n->data());
        append(result, "?>");
        break;*/
    case Node::COMMENT_NODE:
/*            // FIXME: Comment content is not escaped, but XMLSerializer (and possibly other callers) should raise an exception if it includes "-->".
        append(result, "<!--");
        append(result, static_cast<const Comment*>(node)->data());
        append(result, "-->");
        break;*/
    case Node::DOCUMENT_NODE:
    case Node::DOCUMENT_FRAGMENT_NODE:
//            break;
    case Node::DOCUMENT_TYPE_NODE:
        // appendDocumentType(result, static_cast<const DocumentType*>(node));
        // break;
    case Node::CDATA_SECTION_NODE: /* {
        // FIXME: CDATA content is not escaped, but XMLSerializer (and possibly other callers) should raise an exception if it includes "]]>".
        const CDATASection* n = static_cast<const CDATASection*>(node);
        append(result, "<![CDATA[");
        append(result, n->data());
        append(result, "]]>");
        break;
    }*/
    case Node::ATTRIBUTE_NODE:
    case Node::ENTITY_NODE:
    case Node::ENTITY_REFERENCE_NODE:
    case Node::NOTATION_NODE:
    case Node::XPATH_NAMESPACE_NODE:
    default:
        ASSERT_NOT_REACHED();
        break;
    }
}

static void appendEndMarkup(Vector<UChar>& result, const Node* node)
{
    if (!node->isElementNode() || shouldSelfClose(node) || (!node->hasChildNodes() && doesHTMLForbidEndTag(node)))
        return;

    result.append('<');
    result.append('/');
    if (node->hasTagName(HTMLNames::divTag))
        append(result, HTMLNames::pTag.toString());
    else
        append(result, static_cast<const Element*>(node)->nodeNamePreservingCase());
    result.append('>');
}

} // namespace WebCore
