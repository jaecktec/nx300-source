/*
 *  ise-default
 *
 * Copyright (c) 2000 - 2010 Samsung Electronics Co., Ltd.
 *
 * Contact: xueyuan zhang <xyz.zhang@samsuang.com>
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


#define Uses_SCIM_UTILITY
#define Uses_SCIM_IMENGINE
#define Uses_SCIM_LOOKUP_TABLE
#define Uses_SCIM_CONFIG_BASE
#define Uses_SCIM_CONFIG_PATH

#ifdef HAVE_CONFIG_H
  #include <config.h>
#endif

#include <scim.h>
#include "kdb_resource.h"
#include "isf_default_imengine.h"

#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#include <errno.h>

#include <signal.h>
#include <unistd.h>

#ifdef HAVE_GETTEXT
  #include <libintl.h>
  #define _(String) dgettext(GETTEXT_PACKAGE,String)
  #define N_(String) (String)
#else
  #define _(String) (String)
  #define N_(String) (String)
  #define bindtextdomain(Package,Directory)
  #define textdomain(domain)
  #define bind_textdomain_codeset(domain,codeset)
#endif

//#define scim_module_init default_LTX_scim_module_init
//#define scim_module_exit default_LTX_scim_module_exit
//#define scim_imengine_module_init default_LTX_scim_imengine_module_init
//#define scim_imengine_module_create_factory default_LTX_scim_imengine_module_create_factory

#define DEFAULT_UUID "d75857a5-4148-4745-89e2-1da7ddaf7999"
#define DEFAULT_NAME "Multilingual/Keyboard"

//#define DEBUG_DEFAULT
#ifdef DEBUG_DEFAULT
#define PRINTFUNC(fmt, arg...) printf("\n[DEFAULT][%s][%d]"fmt"\n",__FUNCTION__,__LINE__, ##arg)
#else
#define PRINTFUNC(fmt, arg...) do {/*nothing*/} while (0)
#endif

#define TIME_COUNT                       2  /*muti tap interval (seconds)*/
#define FLUSH_KEY                         0x8001
#define UTF8_SIZE                          6

#ifndef ISF_DEFAULT_ICON_FILE
    #define ISF_DEFAULT_ICON_FILE           (ISF_ICONDIR "/isf-default.png")
#endif

static ConfigPointer _scim_config (0);

extern "C" {
    void scim_module_init (void)
    {
        bindtextdomain (GETTEXT_PACKAGE, ISF_DEFAULT_LOCALEDIR);
        bind_textdomain_codeset(GETTEXT_PACKAGE, "UTF-8");
    }

    void scim_module_exit (void)
    {
        _scim_config.reset ();
    }

    uint32 scim_imengine_module_init (const ConfigPointer &config)
    {
        _scim_config = config;

        return 1;
    }

    IMEngineFactoryPointer scim_imengine_module_create_factory (uint32 engine)
    {
        DefaultFactory *factory = 0;

        try {
            factory = new DefaultFactory (_scim_config);
        } catch (...) {
            delete factory;
            factory = 0;
        }

        return factory;
    }
}

DefaultFactory::DefaultFactory (const ConfigPointer &config)
    :m_config(config)
{
    PRINTFUNC("");
    m_uuid = DEFAULT_UUID;
    m_name = _(DEFAULT_NAME);
    m_lang  = "Other";
        
    set_languages ("nl_NL,nl_BE,en_US,en_GB,en_AU,en_CA,en_NZ,en_IE,en_ZA,en_JM,"
                           "en_BZ,en_TT,en_ZW,en_PH,fr_FR,fr_BE,fr_CA,fr_CH,fr_LU,fr_MC,"
                           "de_DE,de_CH,de_AT,de_LU,de_LI,it_IT,it_CH,pt_BR,pt_PT,es_ES,"
                           "es_MX,es_GT,es_CR,es_PA,es_DO,es_VE,es_CO,es_PE,es_AR,"
                           "es_EC,es_CL,es_UY,es_PY,es_BO,es_SV,es_HN,es_NI,es_PR,eu_ES,"
                           "ca_ES,da_DK,af_AF,is_IS,fi_FI,ms_MY,ms_BN,no_NO,sv_SE,sv_FI,"
                           "cs_CZ,hu_HU,pl_PL,ro_RO,sr_RS,sk_SK,sl_SI,et_EE,lv_LV,lt_LT,el_GR,"
                           "bg_BG,kk_KZ,mk_MK,ru_RU,sr_RS,uk_UA,tr_TR,uz_UZ,th_TH,he_IL,"
                           "ar_SA,ar_IQ,ar_EG,ar_LY,ar_DZ,ar_MA,ar_TN,ar_OM,ar_YE,ar_SY,ar_JO,"
                           "ar_LB,ar_KW,ar_AE,ar_BH,ar_QA,ur_PK,vi_VN,hi_IN,te_IN,mr_IN,ta_IN,"
                           "bn_IN,gu_IN,ml_IN,pa_IN,ka_GE,az_IR,gl_ES,ha_BJ,ga_IE,si_LK,cy_UK,"
                           "xh_ZA,yo_NG,zu_ZA");

    m_reload_signal_connection = m_config->signal_connect_reload(slot(this, &DefaultFactory::reload_config));
    reload_config(m_config);
}

DefaultFactory::~DefaultFactory ()
{
    PRINTFUNC("");
    m_reload_signal_connection.disconnect ();
}

void
DefaultFactory::load_resource ()
{
    PRINTFUNC("CALLED");
}

WideString
DefaultFactory::get_name () const
{
    PRINTFUNC("");
    return utf8_mbstowcs (m_name);
}

WideString
DefaultFactory::get_authors () const
{
    PRINTFUNC("");
    return utf8_mbstowcs (String (_("Copyright (C) 2010 BST Input Service")));
}

WideString
DefaultFactory::get_credits () const
{
    PRINTFUNC("");
    return WideString ();
}

WideString
DefaultFactory::get_help () const
{
    PRINTFUNC("");
    String help;

    help =  String (_("\n\n"
                      "    Press Space or Return to commit\n"
                      "    the inputed string and exit this mode."));

    return utf8_mbstowcs (help);
}

String
DefaultFactory::get_uuid () const
{
    PRINTFUNC("");
    return m_uuid;
}

String
DefaultFactory::get_icon_file () const
{
    PRINTFUNC("");
    return String (ISF_DEFAULT_ICON_FILE);
}

void
DefaultFactory::reload_config(const ConfigPointer &config)
{
    PRINTFUNC("");
    if (config.null())
	return;

    m_lang = config->read(String (SCIM_CONFIG_SYSTEM_INPUT_LANGUAGE), m_lang);
    PRINTFUNC("receviced lang is %s", m_lang.c_str());
}

IMEngineInstancePointer
DefaultFactory::create_instance (const String &encoding, int id)
{
    PRINTFUNC("");
    return new DefaultInstance (this, encoding, id);
}

unsigned int DefaultInstance::m_prevkeyval = 0;
int DefaultInstance::m_counter = 0;
  
DefaultInstance::DefaultInstance (DefaultFactory *factory,
                                const String  &encoding,
                                int            id)
    : IMEngineInstanceBase (factory, encoding, id)
{
    PRINTFUNC("");
    
    char label[2]= {0,0};
    std::vector <WideString> labels;

    m_shift_pressed = false;
    m_caps_lock = false;
    m_lang = IM_LANGUAGE_ENGLISH;
    m_precharval = 0;
    m_keypad_layout = I_HQD;
    
    for (int i = 1; i < 10; ++i) 
    {
        label[0] = '0' + i;
        labels.push_back (utf8_mbstowcs (label));
    }

    m_lookup_table.set_candidate_labels (labels);
    m_lookup_table_def_page_size = (int) labels.size ();
    m_lookup_table.set_page_size(m_lookup_table_def_page_size);
}

DefaultInstance::~DefaultInstance ()
{
    PRINTFUNC("");
}

bool
DefaultInstance::process_key_event (const KeyEvent& key)
{
    PRINTFUNC("CALLED");   
    bool ret = true;
    PRINTFUNC("key value is 0x%x", key.code);

    if (key.is_key_press()) 
    {
        ret =  _process_keypress (key);
    }
    else if (key.is_key_release()) 
    {
        /* ignore key release. */
        ret = _process_keyrelease (key);
    }

    else 
    {
        /* do nothing */
        ret = false;
    }
  
    return ret;
}

void
DefaultInstance::move_preedit_caret (unsigned int pos)
{
    PRINTFUNC("");
}

void
DefaultInstance::select_candidate (unsigned int index)
{
    PRINTFUNC("");
}

void
DefaultInstance::update_lookup_table_page_size (unsigned int page_size)
{
    PRINTFUNC("page_size is %d", page_size);

    SCIM_DEBUG_IMENGINE(2) << "update_lookup_table_page_size.\n";

    m_lookup_table.set_page_size (page_size);

}

void
DefaultInstance::lookup_table_page_up ()
{
    PRINTFUNC("");
}

void
DefaultInstance::lookup_table_page_down ()
{
    PRINTFUNC("");
}

void
DefaultInstance::reset()
{
    PRINTFUNC("");
    flush();
}

void
DefaultInstance::flush()
{

}

void
DefaultInstance::focus_in ()
{
    PRINTFUNC("");
}

void
DefaultInstance::focus_out ()
{
    PRINTFUNC("");
    flush();
}

void
DefaultInstance::trigger_property (const String &property)
{
    PRINTFUNC("");
}

void
DefaultInstance::multitap_timeout_cb(int sig)
{
    PRINTFUNC("**********alarm!***************");  
    m_prevkeyval = 0;
    m_counter = 0;
    PRINTFUNC("m_counter = %d", m_counter);
    return;
}

void
DefaultInstance::multitap_timer_start()
{
    PRINTFUNC( "CALLED");
    signal(SIGALRM, multitap_timeout_cb);
    alarm(TIME_COUNT);
}

void
DefaultInstance::multitap_timer_stop()
{
    PRINTFUNC( "CALLED");
    alarm(0);
}

bool
DefaultInstance::_process_keyrelease (const KeyEvent &key)
{
    PRINTFUNC("CALLED");
    if(I_HQD != m_keypad_layout)  //3//3x4 and 5x4 modes
    {
       multitap_timer_start();		  
    }
    return false;
}

bool
DefaultInstance::_process_keypress (const KeyEvent &key_raw)
{
    PRINTFUNC( "CALLED");
    KeyEvent key = key_raw;
    unsigned int keyvalue;

    multitap_timer_stop();
    keyvalue = key.code;
    
    if(m_lang >= IM_LANGUAGE_CNT)
    {
        return false;
    }
        
    if(I_HQD == m_keypad_layout)
    {
        if(SCIM_KEY_space == key.code ||
            SCIM_KEY_Return == key.code || SCIM_KEY_KP_Enter == key.code ||
            SCIM_KEY_BackSpace == key.code || SCIM_KEY_3270_DeleteWord == key.code)
        {
            return false;
        }
        else if(FLUSH_KEY == key.code)
        {
            return true;
        }
        
        if(IM_LANGUAGE_ENGLISH == m_lang)
        {
            return false;
        }
        if(!keypad_process_qwerty(key))
            return true;
    }
    else if(I_HPD == m_keypad_layout)
    {
        if(SCIM_KEY_space == key.code)
        {
            unsigned char buf[UTF8_SIZE + 1] = {0,};
            if(m_precharval)
            {
                hide_preedit_string (); 
                utf8_wctomb(buf, m_precharval, UTF8_SIZE);
                commit_string(utf8_mbstowcs((char *)buf));
                m_precharval = 0;
                return true;
            }
            
            return false;
        }
        else if(SCIM_KEY_Return == key.code || SCIM_KEY_KP_Enter == key.code)
        {
            unsigned char buf[UTF8_SIZE + 1] = {0,};
            if(m_precharval)
            {
                utf8_wctomb(buf, m_precharval, UTF8_SIZE);
                commit_string(utf8_mbstowcs((char *)buf));
                hide_preedit_string (); 
                m_precharval = 0;
                return true;
            }
            
            return false;        

        }
        else if(SCIM_KEY_BackSpace == key.code || SCIM_KEY_3270_DeleteWord == key.code)
        {
            if(m_precharval)
            {
                PRINTFUNC("Have preedit string");
                hide_preedit_string (); 
                m_precharval = 0;
                return true;
            }
            
            return false;
        }        
        else if(FLUSH_KEY == key.code)
        {
            return true;
        }
        
        if(!keypad_process_3x4(key))
            return true;
    }

    m_prevkeyval = keyvalue;
    return true;
}

bool
DefaultInstance::keypad_process_qwerty (KeyEvent &key)
{
    PRINTFUNC( "CALLED");
    unsigned char buf[UTF8_SIZE + 1] = {0,};

    if((key.code >= 'a' && key.code <= 'z') ||
        (key.code >= 'A' && key.code <= 'Z'))  // 26 letters
    {
        key.code = tolower(key.code);
        unsigned char index = HQDConversion[key.code];
        if(m_shift_pressed)
        {
            key.code = g_QWERTY_UPPER_CASE_LETTER[m_lang][index];
        }
        else
        {
            key.code = g_QWERTY_LOWER_CASE_LETTER[m_lang][index];
        } 
    }

    utf8_wctomb(buf, key.code, UTF8_SIZE);

    if(!key.code)
        return false;
    
    commit_string(utf8_mbstowcs((char *)buf));

    return true;
}

bool
DefaultInstance::keypad_process_3x4(KeyEvent &key)
{
    PRINTFUNC( "CALLED");
    unsigned int index = key.code - '1';
    WideString wstr;
    unsigned char buf[UTF8_SIZE + 1] = {0,};
    unsigned int keyvalue = key.code;
    
    if(index > MAXKEYS_3x4)
        return false;

    if(key.code == m_prevkeyval)  //the same key pressed
    {
        PRINTFUNC("m_prekeyval = 0x%x, key.code = 0x%x", m_prevkeyval, key.code);
        m_counter++;
    }
    else //the different key pressed
    {
        m_counter = 0;        
    }
    
    PRINTFUNC("m_counter = %d", m_counter);
    if((m_counter >= MAXCHARS_3x4) ||(!g_3x4_MultiTap_NoShift[m_lang][index][m_counter]))
        m_counter = 0;

    if(m_shift_pressed)
    {
        key.code = g_3x4_MultiTap_Shift[m_lang][index][m_counter];
    }
    else
    {
        key.code = g_3x4_MultiTap_NoShift[m_lang][index][m_counter];      
    }  

    if(!key.code)
        return false;

    hide_preedit_string ();
    if(keyvalue!= m_prevkeyval && m_precharval)
    {  
        PRINTFUNC("Commit pre key~~~");
        utf8_wctomb(buf, m_precharval, UTF8_SIZE);
        commit_string(utf8_mbstowcs((char *)buf));
    }

    memset(buf, 0, (UTF8_SIZE + 1) * sizeof(char));
    utf8_wctomb(buf, key.code, UTF8_SIZE);
    wstr = utf8_mbstowcs((char *)buf);
    if (wstr.length ()) 
    {
        AttributeList attrs;
        attrs.push_back(Attribute(0, m_preedit.length(), SCIM_ATTR_DECORATE, SCIM_ATTR_DECORATE_UNDERLINE));
        attrs.push_back(Attribute(m_preedit.length(), wstr.length() - m_preedit.length(), SCIM_ATTR_DECORATE, SCIM_ATTR_DECORATE_HIGHLIGHT));
        show_preedit_string ();
        update_preedit_string (wstr, attrs);
        update_preedit_caret (wstr.length());
    } 
    else
    {
        hide_preedit_string ();
    }       

    m_precharval = key.code;

    return true;
}

bool
DefaultInstance::keypad_process_5x4(KeyEvent &key)
{
    PRINTFUNC( "CALLED");

    return false;
}

bool 
DefaultInstance::special_key_filter(KeyEvent &key)
{
    PRINTFUNC("Called");
    return false;
}

void
DefaultInstance::process_helper_event (const String &helper_uuid, const Transaction &trans)
{
    PRINTFUNC("CALLED");
    int cmd = 0;
    uint32 value = 0;
    
    if(!(const_cast<Transaction &>(trans)).get_command(cmd))
        return;
    if(!(const_cast<Transaction &>(trans)).get_data(value))
        return;
    
    PRINTFUNC("\n******cmd is %d ******", cmd);
    PRINTFUNC("\n******value is %d ******", value);
    
    if(DEFAULT_CMD_LANGUAGE == cmd)
    {
        m_lang = value;
        if(m_lang >= IM_LANGUAGE_CNT)
        {
            m_lang = IM_LANGUAGE_ENGLISH;
        }
    }
    else if(DEFAULT_CMD_COMPLETION == cmd)
    {
        
    }
    else if(DEFAULT_CMD_SHIFTMODE == cmd)
    {
        m_shift_pressed = value;
    }
    else if(DEFAULT_CMD_KEYPAD  == cmd)
    {
        m_keypad_layout = value;
    }    
}
//vim: ts=4:nowrap:ai:expandtab:
