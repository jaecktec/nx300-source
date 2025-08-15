/*
 * Copyright 2012-2013 Samsung Electronics Co., Ltd.
 *
 * Licensed under the Flora License, Version 1.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://floralicense.org/license/
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 */

#define Uses_SCIM_UTILITY
#define Uses_SCIM_IMENGINE
#define Uses_SCIM_LOOKUP_TABLE
#define Uses_SCIM_CONFIG_BASE
#define Uses_SCIM_CONFIG_PATH

#include <Elementary.h>
#include <Ecore_IMF.h>
#include <Ecore_X.h>
#include "ise.h"

#ifdef HAVE_CONFIG_H
  #include <config.h>
#endif

#include <scim.h>
#include <string.h>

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

using namespace scim;
#define _EDJ(x) elm_layout_edje_get(x)

static Evas_Object* create_ise_setup_eo (Evas_Object *parent, Evas_Object *naviframe);
static void load_config (const ConfigPointer &config);
static void save_config (const ConfigPointer &config);
static bool query_changed ();
void setting_value_changed_cb() {}
bool process_option_key_window_events(char *Str) {}

ConfigPointer _scim_config (0);
static Evas_Object *radio_grp;
static int item;

Evas_Object *main_window=NULL;

static struct LAYOUT_DATA
{
    Evas_Object *layout_main;
    Evas_Object *naviframe;
} layout_data;


extern "C" {
    void scim_module_init (void)
    {
    }

    void scim_module_exit (void)
    {
    }

    Evas_Object* scim_setup_module_create_ui (Evas_Object *parent, Evas_Object *layout)
    {
        setlocale(LC_ALL, "");
        bindtextdomain(PACKAGE, LOCALEDIR);
        textdomain(PACKAGE);
        return create_ise_setup_eo (parent, layout);
    }

    String scim_setup_module_get_category (void)
    {
        return String ("Helper");
    }

    String scim_setup_module_get_name (void)
    {
        return String ("Default ISE");
    }

    String scim_setup_module_get_description (void)
    {
        return String (("Setup Module of Default ISE."));
    }

    void scim_setup_module_load_config (const ConfigPointer &config)
    {
        load_config (config);
    }

    void scim_setup_module_save_config (const ConfigPointer &config)
    {
        save_config (config);
    }

    bool scim_setup_module_query_changed ()
    {
        return query_changed ();
    }

    bool scim_setup_module_key_proceeding (int key_type)
    {
        return false;
    }
}

static void load_config (const ConfigPointer &config)
{
    if (!config.null ()) {
        _scim_config = config;
        _scim_config->reload();
    }
}

static void save_config (const ConfigPointer &config)
{
}

static bool query_changed ()
{
    return EINA_FALSE;
}

static void radio_clicked (void *data, Evas_Object *obj, void *event_info)
{
    item = (int)(data);
    LOGD("item:%d  selected !\n", item);
}

static Evas_Object * create_ise_setup_eo (Evas_Object *parent, Evas_Object *naviframe)
{
    return NULL;
}

/*
vi:ts=4:nowrap:ai:expandtab
*/
