#ifndef Reader_h
#define Reader_h

#include "Frame.h"
#include "IntRect.h"
#include "Node.h"

#include <FontDescription.h>
#include <vector>



//#define TIZEN_READER_LOG
#if defined(TIZEN_READER_LOG)
//#define TIZEN_READER_HTML_DEBUG
#endif

namespace WebCore {

class ReaderArticleResult {
private:
    String m_strUrl;
    String m_strHtml;
public:
    const String& url() { return m_strUrl; }
    void setUrl(const String& url) { m_strUrl = url; }
    const String& html() { return m_strHtml; }
    void setHtml(const String& html) { m_strHtml = html; }
};

class Reader {
private:
    Reader(void);

    // default Reader view size enumeration
    static const int s_readerDefaultViewWidth = 400;
    static const int s_readerDefaultViewHeight = 600;

public:
    /**
     * Set the Reader view's width & height value
     * for other devices
     *
     * @param [in]  width       width of reader view
     * @param [in]  height      height of reader view
     */
    void setSize(unsigned width, unsigned height);

    /**
     * Getting instance of Reader class.
     *
     * @return instance
     */
    static inline Reader* getInstance()
    {
        static Reader Reader;
        return &Reader;
    }

    /**
     * extract main article from the contents.
     *
     * @param [in]  Frame                   Frame on which hit test is doing
     * @param [out] ReaderArticleResult     object ReaderArticleResult
     * @param [in]  width   maximum width of Reader's image
     * @param [in]  height  maximum height of Reader's image
     *
     * @return  true if in specified location there is article, false if not
     */
    bool extractArticle(WebCore::Frame*, ReaderArticleResult&,
        unsigned width = s_readerDefaultViewWidth, unsigned height = s_readerDefaultViewHeight);

private:
    // flag definitions for TagInfo::uFlag
    enum FlagTagInheritance {
        FlagTagA = 0x01,
        FlagTagList = 0x02, // ul, ol, dl
        FlagTagStrong = 0x04,
        FlagTagP = 0x08,
        FlagTagH = 0x10
    };

    // type definitions for TagInfo::tagVisibility
    enum TagVisibility {
        TagVisible,
        TagAvailable,
        TagPending,
        TagInvisible,
        TagBoundary,
        TagDontcare
    };

    class TagInfo {
    public:
        size_t posInHtmlStart;
        size_t posInHtmlEnd;
        unsigned uFlag;
        TagVisibility tagVisibility;

        TagInfo();
    };

    // type definitions for Reader::m_titleStatus and BoundaryInfo::titleStatus
    enum TitleStatus {
        TitleUnknown,
        TitleNotExist,
        TitleExist,
    };

    enum ResetOptions {
        ResetAll,
        ResetPartially
    };

    // Information of each <div> and <article>
    class BoundaryInfo {
    public:
        unsigned normalTextNodesLength;
        unsigned linkTextNodesLength;

        unsigned linkNodesCount;

        unsigned imageCount;
        unsigned visibleImageCount;

        size_t posInHtmlStart;
        size_t posInHtmlEnd;

        TitleStatus titleStatus;

    public:
        BoundaryInfo();

        /**
         * Reset member variables
         */
        void reset();

        /**
         * reset member variables
         *
         */
        bool calculateIfArticle(TitleStatus&);
    };

    // Categorize text font info by size, italic, text count and weight
    class ContentsTextFontInfo {
    public:
        unsigned uTextCount;
        const RenderStyle* pStyle;

        // rendered text located region which have same font
        IntRect rectRegion;

        // static const values
        static const unsigned int s_uCandidateMax = 5;
        static const unsigned int s_uCandidateMinimumTextLength = 20;

        // candidate start text node array info
        unsigned int uCandidateCount;
        Node* pCandidateNodes[s_uCandidateMax];
    public:
        ContentsTextFontInfo(const RenderStyle*);
        ContentsTextFontInfo(const ContentsTextFontInfo&);
        ContentsTextFontInfo& operator =(const ContentsTextFontInfo&);

        // expand font located region
        void expandRegion(const IntRect&);

        // append eligible candidate TextNode object
        int appendCandidateNode(Node*);
    };

    class ContentsTextAnalysor {
    public:
        // categorize rendered font info
        static int categorizeRenderedFont(Node*, Vector<ContentsTextFontInfo>&);
        // get font index of RenderStyle
        static int getCategorizedFontIndex(const RenderStyle*, const Vector<ContentsTextFontInfo>&);

        // analyze whole contents' node
        static void analyzeContents(Node*, Vector<ContentsTextFontInfo>&);

        // get nearest parent that is container like div, article, span, body
        static Node *getBoundaryNode(Node*);

        // Get node's available rect information
        // sometimes there are some differences between getRect() and renderRect()
        static IntRect getNodeRect(Node*);

        // Node type checking functions
        static bool isHiddenNode(Node*);
        static bool isUnnecessaryNode(Node*);
        static bool isHTagTypeNode(Node*);
        static bool isListTypeNode(Node*);

    };

private:

    Vector<BoundaryInfo> m_vBoundary;

    Vector<ContentsTextFontInfo> m_vTextFontInfo;

    unsigned m_viewWidth;
    unsigned m_viewHeight;

    String m_baseUrl;

    Vector<UChar> m_html;

    IntRect m_articleFontRect;

    TitleStatus m_titleStatus;

#if defined(TIZEN_READER_LOG)
    // write log files
    bool writeLogFiles(Node*, String&);
#endif

    // reset member variables
    void reset(ResetOptions option = ResetAll);

    // normal text length in m_vBoundary
    unsigned currentNormalTextLength();

    // Removing specified tags from node.
    void removeTagsFromNode(PassRefPtr<Node>, const QualifiedName&);

    // Preparing node for further analysis - cloning, remove unnecessary tags
    bool createHtmlWithArticle(WebCore::Frame*);

    // makeHeadString of result Reader.html
    void makeHeadString(String&);

    // Remove styles, and analyze node. Invoked recursively will pass all nodes.
    bool stripAndScoreNode(Node*, TagInfo);

    // shrink boundary in html string
    void shrinkInHtml(BoundaryInfo&);

    // shrink tag in html string
    void shrinkInHtml(TagInfo&);

    // Processing image node to fit it to reader's size
    void processImageNode(Node*);
};

}
#endif // Reader_h
