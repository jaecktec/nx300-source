#include "label_properties_bin_parser.h"

#include "put_record.h"
Label_properties_bin_Parser* Label_properties_bin_Parser::m_instance = NULL;

Label_properties_bin_Parser::Label_properties_bin_Parser() {
    m_size = 0;
    memset(m_label_properties_frame, 0, sizeof(SclLabelProperties) * MAX_SCL_LABEL_PROPERTIES * MAX_SIZE_OF_LABEL_FOR_ONE);
}

Label_properties_bin_Parser::~Label_properties_bin_Parser() {
    m_size = 0;
}

Label_properties_bin_Parser* Label_properties_bin_Parser::get_instance() {
    if (m_instance == NULL) {
        m_instance = new Label_properties_bin_Parser();
    }
    return m_instance;
}
void Label_properties_bin_Parser::init(const FileStorage& storage, int offset, int size, IParserInfo_Provider* parserInfoProvider) {
    m_storage.setStringProvider(parserInfoProvider);
    m_storage.getStorage(storage, offset, size);
    this->parserInfoProvider = parserInfoProvider;
    parsing_label_properties_frame();
}
const int
Label_properties_bin_Parser::get_size() {
    return m_size;
}

//recompute_layout will change the table
PSclLabelPropertiesTable Label_properties_bin_Parser::get_label_properties_frame() {
    return m_label_properties_frame;
}

void Label_properties_bin_Parser::parsing_label_properties_frame() {
    // skip data_size
    m_storage.advance(8);

    m_size = m_storage.get<sint_t>(4);
    int maxj = m_storage.get<sint_t>(4);

    if (parserInfoProvider == NULL) {
        printf("Error parserInfoProvider is NULL\n");
        return;
    }

    Label_properties_record_width record_width;
    set_label_properties_record_width(*parserInfoProvider, record_width);
    for (int i = 0; i < m_size; ++i) {
        for (int j = 0; j < maxj; ++j) {
            SclLabelProperties &cur = m_label_properties_frame[i][j];
            decode_label_properties_record(&cur, record_width);
        }
    }
#ifdef __SCL_TXT_DEBUG
    put_label_properties_frame(DECODE, m_label_properties_frame);
#endif
}

void
Label_properties_bin_Parser::decode_color(SclColor& color, int width) {
    if (width <= 0) return;

    color.r = m_storage.get<sint_t>(width);
    color.g = m_storage.get<sint_t>(width);
    color.b = m_storage.get<sint_t>(width);
    color.a = m_storage.get<sint_t>(width);
}
void
Label_properties_bin_Parser::decode_label_properties_record(const PSclLabelProperties cur, const Label_properties_record_width& record_width) {
    cur->valid = (sclboolean)true;

    //label_name
    m_storage.getString(&(cur->label_type), record_width.label_type, m_string_collector);
    //font_name
    m_storage.getString(&(cur->font_name), record_width.font_name, m_string_collector);

    //font_size
    cur->font_size = m_storage.get<sint_t>(record_width.font_size);
    //font color
        for (int i = 0; i < SCL_SHIFT_STATE_MAX; ++i) {
            for (int j = 0; j < SCL_BUTTON_STATE_MAX; ++j) {
                decode_color(cur->font_color[i][j], record_width.font_color);
            }
        }

    //alignment
    cur->alignment = (SCLLabelAlignment)m_storage.get<sint_t>(record_width.alignment);

    //padding_x
    cur->padding_x = m_storage.get<sint_t>(record_width.padding_x);

    //padding_y
    cur->padding_y = m_storage.get<sint_t>(record_width.padding_y);

    //inner_width
    cur->inner_width = m_storage.get<sint_t>(record_width.inner_width);

    //inner_height
    cur->inner_height = m_storage.get<sint_t>(record_width.inner_height);

    //shadow_distance
    cur->shadow_distance = m_storage.get<sint_t>(record_width.shadow_distance);

    //shadow_direction
    cur->shadow_direction = (SCLShadowDirection)m_storage.get<sint_t>(record_width.shadow_direction);

    //shadow_color
        for (int i = 0; i < SCL_SHIFT_STATE_MAX; ++i) {
            for (int j = 0; j < SCL_BUTTON_STATE_MAX; ++j) {
                decode_color(cur->shadow_color[i][j], record_width.shadow_color);
            }
        }
}
