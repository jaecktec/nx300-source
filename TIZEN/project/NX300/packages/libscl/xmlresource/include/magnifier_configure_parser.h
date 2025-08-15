#ifndef __Magnifier_Configure_Parser__H__
#define __Magnifier_Configure_Parser__H__
#include <libxml/parser.h>
#include "sclres_type.h"

typedef SclMagnifierWndConfigure *PSclMagnifierWndConfigure;

class Magnifier_Configure_Parser {
public:
    ~Magnifier_Configure_Parser();
    static Magnifier_Configure_Parser *get_instance();
    void init();

    PSclMagnifierWndConfigure get_magnifier_configure();

    //just for debug
    void print_magnifier_configure_table();

    //These private methods for parsing
private:
    Magnifier_Configure_Parser();
    void parsing_magnifier_configure();
    void parsing_label_area(const xmlNodePtr);
    void parsing_background_images(const xmlNodePtr);
    void parsing_padding_values(const xmlNodePtr);

private:
    static Magnifier_Configure_Parser *m_instance;
    SclMagnifierWndConfigure m_magnifier_configure;

private:
    class DestructHelper {
    public:
        ~DestructHelper() {
            if (Magnifier_Configure_Parser::m_instance != NULL)
                delete m_instance;
        }
    };
    static DestructHelper des;
};


#endif
