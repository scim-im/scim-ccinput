/*
 *  CCInput
 *
 *  Copyright (C) 2003, 2004 CCOSS, Inc.
 *
 *
 *  CCInput is free software; you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published
 *  by the Free Software Foundation; either version 2 of the License,
 *  or (at your option) any later version.
 *
 *  CCInput is distributed in the hope that it will be useful, but
 *  WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program; if not, write to the Free Software
 *  Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
 *
 *  Authors: Lin ShiQun <linshiqun@ccoss.com.cn>
 *
 */

#define Uses_SCIM_CONFIG_BASE
#define Uses_SCIM_UTILITY
#define Uses_SCIM_ICONV

#ifdef HAVE_CONFIG_H
  #include <config.h>
#endif

#include <libintl.h>
#include <gtk/gtk.h>
#include "scim.h"

#include <stdio.h>

#ifndef INPUT_METHOD_NAME 
  #define INPUT_METHOD_NAME "ccinput"
#endif

#ifndef SCIM_ICONDIR
    #define SCIM_ICONDIR "/usr/share/scim/icons"
#endif

#define _(String) dgettext(GETTEXT_PACKAGE,String)
#define N_(String) (String)

#include <scim.h>
using namespace scim;

#define scim_module_init ccin_imengine_setup_LTX_scim_module_init
#define scim_module_exit ccin_imengine_setup_LTX_scim_module_exit

#define scim_setup_module_create_ui       ccin_imengine_setup_LTX_scim_setup_module_create_ui
#define scim_setup_module_get_category    ccin_imengine_setup_LTX_scim_setup_module_get_category
#define scim_setup_module_get_name        ccin_imengine_setup_LTX_scim_setup_module_get_name
#define scim_setup_module_get_description   ccin_imengine_setup_LTX_scim_setup_module_get_description
#define scim_setup_module_load_config     ccin_imengine_setup_LTX_scim_setup_module_load_config
#define scim_setup_module_save_config     ccin_imengine_setup_LTX_scim_setup_module_save_config
#define scim_setup_module_query_changed   ccin_imengine_setup_LTX_scim_setup_module_query_changed


#define SCIM_CONFIG_IMENGINE_CCIN_FUZZY_WANG_HUANG_KEY    "/IMEngine/Chinese/CCIN/FuzzyWangHuangKey"
#define SCIM_CONFIG_IMENGINE_CCIN_FUZZY_AN_ANG_KEY    "/IMEngine/Chinese/CCIN/FuzzyAnAngKey"
#define SCIM_CONFIG_IMENGINE_CCIN_FUZZY_EN_ENG_KEY    "/IMEngine/Chinese/CCIN/FuzzyEnEngKey"
#define SCIM_CONFIG_IMENGINE_CCIN_FUZZY_IN_ING_KEY    "/IMEngine/Chinese/CCIN/FuzzyInIngKey"
#define SCIM_CONFIG_IMENGINE_CCIN_FUZZY_C_CH_KEY    "/IMEngine/Chinese/CCIN/FuzzyCChKey"
#define SCIM_CONFIG_IMENGINE_CCIN_FUZZY_S_SH_KEY    "/IMEngine/Chinese/CCIN/FuzzySShKey"
#define SCIM_CONFIG_IMENGINE_CCIN_FUZZY_Z_ZH_KEY    "/IMEngine/Chinese/CCIN/FuzzyZZhKey"
#define SCIM_CONFIG_IMENGINE_CCIN_FUZZY_F_H_KEY    "/IMEngine/Chinese/CCIN/FuzzyFHKey"
#define SCIM_CONFIG_IMENGINE_CCIN_FUZZY_L_N_KEY    "/IMEngine/Chinese/CCIN/FuzzyLNKey"
#define SCIM_CONFIG_IMENGINE_CCIN_FUZZY_K_G_KEY    "/IMEngine/Chinese/CCIN/FuzzyKGKey"
#define SCIM_CONFIG_IMENGINE_CCIN_FUZZY_R_L_KEY    "/IMEngine/Chinese/CCIN/FuzzyRLKey"

#define SCIM_CONFIG_IMENGINE_CCIN_SHUANGPIN_KEY    "/IMEngine/Chinese/CCIN/ShuangpinKey"
#define SCIM_CONFIG_IMENGINE_CCIN_SHUANGPIN_KIND_KEY    "/IMEngine/Chinese/CCIN/ShuangpinKindKey"
#define SCIM_CONFIG_IMENGINE_CCIN_GBK_KEY    "/IMEngine/Chinese/CCIN/GbkKey"

static GtkWidget * create_setup_window ();
static void        load_config (const ConfigPointer &config);
static void        save_config (const ConfigPointer &config);
static bool        query_changed ();

// Module Interface.
extern "C" {
    void scim_module_init (void)
    {
        bindtextdomain (GETTEXT_PACKAGE, SCIM_CCINPUT_LOCALEDIR);
        bind_textdomain_codeset (GETTEXT_PACKAGE, "UTF-8");
    }

    void scim_module_exit (void)
    {
    }

    GtkWidget * scim_setup_module_create_ui (void)
    {
        return create_setup_window ();
    }

    String scim_setup_module_get_category (void)
    {
        return String ("IMEngine");
    }

    String scim_setup_module_get_name (void)
    {
        return String (_("CC Input"));
    }

    String scim_setup_module_get_description (void)
    {
        return String (_("GongChuang, A IMEngine Module which uses Pinyin."));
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
} // extern "C"

static bool    __config_Fuzzy_Wang_Huang = false;
static bool    __config_Fuzzy_An_Ang     = false;
static bool    __config_Fuzzy_En_Eng     = false;
static bool    __config_Fuzzy_In_Ing     = false;
static bool    __config_Fuzzy_C_Ch       = false;
static bool    __config_Fuzzy_S_Sh       = false;
static bool    __config_Fuzzy_Z_Zh       = false;
static bool    __config_Fuzzy_F_H        = false;
static bool    __config_Fuzzy_L_N        = false;
static bool    __config_Fuzzy_K_G        = false;
static bool    __config_Fuzzy_R_L        = false;

static bool    __config_shuangpin        = false;
static String  __config_Shuangpin_Kind   = "chinesestar";
static bool    __config_GBK              = false;

static bool    __have_changed            = false;

// The shuangpin kinds: config value, label and keyboard map picture.
struct ShuangpinKind
{
    const char *key;
    const char *label;
    const char *image;
};

static const ShuangpinKind __shuangpin_kinds [] = {
    { "chinesestar", N_("chinesestar"), "sp_st.png" },
    { "nature",      N_("nature"),      "sp_zr.png" },
    { "microsoft",   N_("microsoft"),   "sp_ms.png" },
    { "ziguang",     N_("ziguang"),     "sp_zg.png" },
    { "abc",         N_("abc"),         "sp_zn.png" },
    { "liu",         N_("liu"),         "sp_ls.png" },
};

static const guint __num_shuangpin_kinds =
    sizeof (__shuangpin_kinds) / sizeof (__shuangpin_kinds [0]);

// A check button bound to a boolean config value.
struct ToggleConfigData
{
    const char *label;
    bool       *value;
    GtkWidget  *widget;
};

static ToggleConfigData __fuzzy_initials [] = {
    { N_("Fuzzy_C_Ch"), &__config_Fuzzy_C_Ch, 0 },
    { N_("Fuzzy_S_Sh"), &__config_Fuzzy_S_Sh, 0 },
    { N_("Fuzzy_Z_Zh"), &__config_Fuzzy_Z_Zh, 0 },
    { N_("Fuzzy_F_H"),  &__config_Fuzzy_F_H,  0 },
    { N_("Fuzzy_L_N"),  &__config_Fuzzy_L_N,  0 },
    { N_("Fuzzy_K_G"),  &__config_Fuzzy_K_G,  0 },
    { N_("Fuzzy_R_L"),  &__config_Fuzzy_R_L,  0 },
    { 0, 0, 0 }
};

static ToggleConfigData __fuzzy_finals [] = {
    { N_("Fuzzy_An_Ang"), &__config_Fuzzy_An_Ang, 0 },
    { N_("Fuzzy_En_Eng"), &__config_Fuzzy_En_Eng, 0 },
    { N_("Fuzzy_In_Ing"), &__config_Fuzzy_In_Ing, 0 },
    { 0, 0, 0 }
};

static ToggleConfigData __fuzzy_others [] = {
    { N_("Fuzzy_Wang_Huang"), &__config_Fuzzy_Wang_Huang, 0 },
    { 0, 0, 0 }
};

static ToggleConfigData __gbk_setup [] = {
    { N_("GBK_setup"), &__config_GBK, 0 },
    { 0, 0, 0 }
};

static GtkWidget * __widget_quanpin_setup          = 0;
static GtkWidget * __widget_shuangpin_setup        = 0;
static GtkWidget * __widget_shuangpin_kind         = 0;
static GtkWidget * __widget_shuangpin_code_command = 0;

// Declaration of internal functions.
static void        setup_widget_value ();
static void        create_setup_sp_window (GtkWidget *notebook);
static void        create_setup_fuzzy_window (GtkWidget *notebook);

// Function implementations.
static guint
shuangpin_kind_index (const String &key)
{
    for (guint i = 0; i < __num_shuangpin_kinds; ++i)
        if (key == __shuangpin_kinds [i].key)
            return i;
    return 0;
}

static void
set_border (GtkWidget *widget, int width)
{
    gtk_widget_set_margin_start (widget, width);
    gtk_widget_set_margin_end (widget, width);
    gtk_widget_set_margin_top (widget, width);
    gtk_widget_set_margin_bottom (widget, width);
}

static void
update_shuangpin_sensitivity ()
{
    if (__widget_shuangpin_kind)
        gtk_widget_set_sensitive (__widget_shuangpin_kind, __config_shuangpin);
    if (__widget_shuangpin_code_command)
        gtk_widget_set_sensitive (__widget_shuangpin_code_command, __config_shuangpin);
}

static void
on_default_toggle_button_toggled (GtkCheckButton *button,
                                  gpointer        user_data)
{
    bool *toggle = static_cast<bool*> (user_data);

    if (toggle) {
        *toggle = gtk_check_button_get_active (button);
        __have_changed = true;
    }
}

static void
on_shuangpin_toggled (GtkCheckButton *button,
                      gpointer        user_data)
{
    // Both radio buttons emit "toggled"; only the newly active one counts.
    if (!gtk_check_button_get_active (button))
        return;

    bool shuangpin = (GTK_WIDGET (button) == __widget_shuangpin_setup);
    if (__config_shuangpin != shuangpin) {
        __config_shuangpin = shuangpin;
        __have_changed = true;
    }
    update_shuangpin_sensitivity ();
}

static void
on_shuangpin_kind_changed (GObject    *object,
                           GParamSpec *pspec,
                           gpointer    user_data)
{
    guint index = gtk_drop_down_get_selected (GTK_DROP_DOWN (object));

    if (index < __num_shuangpin_kinds &&
        __config_Shuangpin_Kind != __shuangpin_kinds [index].key) {
        __config_Shuangpin_Kind = __shuangpin_kinds [index].key;
        __have_changed = true;
    }
}

static void
on_show_shuangpin_code_clicked (GtkButton *button,
                                gpointer   user_data)
{
    const ShuangpinKind &kind =
        __shuangpin_kinds [shuangpin_kind_index (__config_Shuangpin_Kind)];
    String title = String (_(kind.label)) + _("shuangpin kind");
    String file  = String (SCIM_ICONDIR) + "/" + kind.image;

    GtkWidget *window = gtk_window_new ();
    gtk_window_set_title (GTK_WINDOW (window), _("shuangpin kind"));
    gtk_window_set_modal (GTK_WINDOW (window), TRUE);
    gtk_window_set_destroy_with_parent (GTK_WINDOW (window), TRUE);
    gtk_window_set_resizable (GTK_WINDOW (window), FALSE);

    GtkRoot *root = gtk_widget_get_root (GTK_WIDGET (button));
    if (GTK_IS_WINDOW (root))
        gtk_window_set_transient_for (GTK_WINDOW (window), GTK_WINDOW (root));

    GtkWidget *vbox = gtk_box_new (GTK_ORIENTATION_VERTICAL, 8);
    set_border (vbox, 8);
    gtk_window_set_child (GTK_WINDOW (window), vbox);

    GtkWidget *frame = gtk_frame_new (title.c_str ());
    gtk_box_append (GTK_BOX (vbox), frame);

    GtkWidget *picture = gtk_picture_new_for_filename (file.c_str ());
    gtk_picture_set_can_shrink (GTK_PICTURE (picture), FALSE);
    set_border (picture, 4);
    gtk_frame_set_child (GTK_FRAME (frame), picture);

    GtkWidget *ok = gtk_button_new_with_mnemonic (_("_OK"));
    gtk_widget_set_halign (ok, GTK_ALIGN_END);
    gtk_box_append (GTK_BOX (vbox), ok);
    g_signal_connect_swapped (ok, "clicked",
                              G_CALLBACK (gtk_window_destroy), window);

    gtk_window_present (GTK_WINDOW (window));
}

// Add a column of check buttons to box.
static void
add_toggle_buttons (GtkWidget *box, ToggleConfigData *data)
{
    for (; data->label; ++data) {
        data->widget = gtk_check_button_new_with_mnemonic (_(data->label));
        gtk_box_append (GTK_BOX (box), data->widget);
        g_signal_connect (data->widget, "toggled",
                          G_CALLBACK (on_default_toggle_button_toggled),
                          data->value);
    }
}

// Add a frame holding a column of check buttons to box.
static void
add_toggle_frame (GtkWidget *box, const char *title, ToggleConfigData *data)
{
    GtkWidget *frame = gtk_frame_new (title);
    set_border (frame, 4);
    gtk_widget_set_vexpand (frame, TRUE);
    gtk_widget_set_hexpand (frame, TRUE);
    gtk_box_append (GTK_BOX (box), frame);

    GtkWidget *vbox = gtk_box_new (GTK_ORIENTATION_VERTICAL, 2);
    set_border (vbox, 4);
    gtk_frame_set_child (GTK_FRAME (frame), vbox);

    add_toggle_buttons (vbox, data);
}

static void
setup_toggle_buttons (ToggleConfigData *data)
{
    for (; data->label; ++data)
        if (data->widget)
            gtk_check_button_set_active (GTK_CHECK_BUTTON (data->widget),
                                         *data->value);
}

GtkWidget *
create_setup_window ()
{
    static GtkWidget *window = 0;

    if (!window) {
        GtkWidget *notebook = gtk_notebook_new ();

        create_setup_sp_window (notebook);
        create_setup_fuzzy_window (notebook);

        window = notebook;

        setup_widget_value ();
    }

    return window;
}

void
setup_widget_value ()
{
    setup_toggle_buttons (__fuzzy_initials);
    setup_toggle_buttons (__fuzzy_finals);
    setup_toggle_buttons (__fuzzy_others);
    setup_toggle_buttons (__gbk_setup);

    if (__widget_shuangpin_setup && __widget_quanpin_setup) {
        gtk_check_button_set_active (
            GTK_CHECK_BUTTON (__config_shuangpin ? __widget_shuangpin_setup
                                                 : __widget_quanpin_setup),
            TRUE);
    }

    if (__widget_shuangpin_kind) {
        gtk_drop_down_set_selected (GTK_DROP_DOWN (__widget_shuangpin_kind),
                                    shuangpin_kind_index (__config_Shuangpin_Kind));
    }

    update_shuangpin_sensitivity ();
}

void
load_config (const ConfigPointer &config)
{
    if (!config.null ()) {
        __config_Fuzzy_Wang_Huang =
            config->read (String (SCIM_CONFIG_IMENGINE_CCIN_FUZZY_WANG_HUANG_KEY),
                          __config_Fuzzy_Wang_Huang);
        __config_Fuzzy_An_Ang =
            config->read (String (SCIM_CONFIG_IMENGINE_CCIN_FUZZY_AN_ANG_KEY),
                          __config_Fuzzy_An_Ang);
        __config_Fuzzy_En_Eng =
            config->read (String (SCIM_CONFIG_IMENGINE_CCIN_FUZZY_EN_ENG_KEY),
                          __config_Fuzzy_En_Eng);
        __config_Fuzzy_In_Ing =
            config->read (String (SCIM_CONFIG_IMENGINE_CCIN_FUZZY_IN_ING_KEY),
                          __config_Fuzzy_In_Ing);
        __config_Fuzzy_C_Ch =
            config->read (String (SCIM_CONFIG_IMENGINE_CCIN_FUZZY_C_CH_KEY),
                          __config_Fuzzy_C_Ch);
        __config_Fuzzy_S_Sh =
            config->read (String (SCIM_CONFIG_IMENGINE_CCIN_FUZZY_S_SH_KEY),
                          __config_Fuzzy_S_Sh);
        __config_Fuzzy_Z_Zh =
            config->read (String (SCIM_CONFIG_IMENGINE_CCIN_FUZZY_Z_ZH_KEY),
                          __config_Fuzzy_Z_Zh);
        __config_Fuzzy_F_H =
            config->read (String (SCIM_CONFIG_IMENGINE_CCIN_FUZZY_F_H_KEY),
                          __config_Fuzzy_F_H);
        __config_Fuzzy_L_N =
            config->read (String (SCIM_CONFIG_IMENGINE_CCIN_FUZZY_L_N_KEY),
                          __config_Fuzzy_L_N);
        __config_Fuzzy_K_G =
            config->read (String (SCIM_CONFIG_IMENGINE_CCIN_FUZZY_K_G_KEY),
                          __config_Fuzzy_K_G);
        __config_Fuzzy_R_L =
            config->read (String (SCIM_CONFIG_IMENGINE_CCIN_FUZZY_R_L_KEY),
                          __config_Fuzzy_R_L);
        __config_shuangpin =
            config->read (String (SCIM_CONFIG_IMENGINE_CCIN_SHUANGPIN_KEY),
                          __config_shuangpin);
        __config_Shuangpin_Kind =
            config->read (String (SCIM_CONFIG_IMENGINE_CCIN_SHUANGPIN_KIND_KEY),
                          __config_Shuangpin_Kind);
        __config_GBK =
            config->read (String (SCIM_CONFIG_IMENGINE_CCIN_GBK_KEY),
                          __config_GBK);

        // Fall back to the default kind for unknown values.
        __config_Shuangpin_Kind =
            __shuangpin_kinds [shuangpin_kind_index (__config_Shuangpin_Kind)].key;

        setup_widget_value ();

        __have_changed = false;
    }
}

void
save_config (const ConfigPointer &config)
{
    if (!config.null ()) {
        config->write (String (SCIM_CONFIG_IMENGINE_CCIN_FUZZY_WANG_HUANG_KEY),
                          __config_Fuzzy_Wang_Huang);
        config->write (String (SCIM_CONFIG_IMENGINE_CCIN_FUZZY_AN_ANG_KEY),
                          __config_Fuzzy_An_Ang);
        config->write (String (SCIM_CONFIG_IMENGINE_CCIN_FUZZY_EN_ENG_KEY),
                          __config_Fuzzy_En_Eng);
        config->write (String (SCIM_CONFIG_IMENGINE_CCIN_FUZZY_IN_ING_KEY),
                          __config_Fuzzy_In_Ing);
        config->write (String (SCIM_CONFIG_IMENGINE_CCIN_FUZZY_C_CH_KEY),
                          __config_Fuzzy_C_Ch);
        config->write (String (SCIM_CONFIG_IMENGINE_CCIN_FUZZY_S_SH_KEY),
                          __config_Fuzzy_S_Sh);
        config->write (String (SCIM_CONFIG_IMENGINE_CCIN_FUZZY_Z_ZH_KEY),
                          __config_Fuzzy_Z_Zh);
        config->write (String (SCIM_CONFIG_IMENGINE_CCIN_FUZZY_F_H_KEY),
                          __config_Fuzzy_F_H);
        config->write (String (SCIM_CONFIG_IMENGINE_CCIN_FUZZY_L_N_KEY),
                          __config_Fuzzy_L_N);
        config->write (String (SCIM_CONFIG_IMENGINE_CCIN_FUZZY_K_G_KEY),
                          __config_Fuzzy_K_G);
        config->write (String (SCIM_CONFIG_IMENGINE_CCIN_FUZZY_R_L_KEY),
                          __config_Fuzzy_R_L);
        config->write (String (SCIM_CONFIG_IMENGINE_CCIN_SHUANGPIN_KEY),
                          __config_shuangpin);
        config->write (String (SCIM_CONFIG_IMENGINE_CCIN_SHUANGPIN_KIND_KEY),
                          __config_Shuangpin_Kind);
        config->write (String (SCIM_CONFIG_IMENGINE_CCIN_GBK_KEY),
                          __config_GBK);

        __have_changed = false;
    }
}

bool
query_changed ()
{
    return __have_changed;
}

static void
create_setup_fuzzy_window (GtkWidget *notebook)
{
    GtkWidget *hbox = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 8);
    set_border (hbox, 4);
    gtk_notebook_append_page (GTK_NOTEBOOK (notebook), hbox,
                              gtk_label_new (_("Fuzzy_Pinyin")));

    add_toggle_frame (hbox, _("fuzzy_initial"), __fuzzy_initials);

    GtkWidget *vbox = gtk_box_new (GTK_ORIENTATION_VERTICAL, 0);
    gtk_widget_set_hexpand (vbox, TRUE);
    gtk_box_append (GTK_BOX (hbox), vbox);

    add_toggle_frame (vbox, _("fuzzy_final"), __fuzzy_finals);
    add_toggle_frame (vbox, _("other"), __fuzzy_others);
}

static void
create_setup_sp_window (GtkWidget *notebook)
{
    GtkWidget *vbox2 = gtk_box_new (GTK_ORIENTATION_VERTICAL, 8);
    set_border (vbox2, 4);
    gtk_notebook_append_page (GTK_NOTEBOOK (notebook), vbox2,
                              gtk_label_new (_("regular")));

    GtkWidget *frame = gtk_frame_new (_("pinyin_setup"));
    set_border (frame, 4);
    gtk_box_append (GTK_BOX (vbox2), frame);

    GtkWidget *vbox = gtk_box_new (GTK_ORIENTATION_VERTICAL, 8);
    set_border (vbox, 4);
    gtk_frame_set_child (GTK_FRAME (frame), vbox);

    __widget_quanpin_setup = gtk_check_button_new_with_label (_("quanpin"));
    gtk_box_append (GTK_BOX (vbox), __widget_quanpin_setup);

    __widget_shuangpin_setup = gtk_check_button_new_with_label (_("shuangpin"));
    gtk_check_button_set_group (GTK_CHECK_BUTTON (__widget_shuangpin_setup),
                                GTK_CHECK_BUTTON (__widget_quanpin_setup));
    gtk_check_button_set_active (GTK_CHECK_BUTTON (__widget_quanpin_setup), TRUE);
    gtk_box_append (GTK_BOX (vbox), __widget_shuangpin_setup);

    GtkWidget *hbox = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 4);
    gtk_box_append (GTK_BOX (vbox), hbox);

    const char *kinds [__num_shuangpin_kinds + 1];
    for (guint i = 0; i < __num_shuangpin_kinds; ++i)
        kinds [i] = _(__shuangpin_kinds [i].label);
    kinds [__num_shuangpin_kinds] = 0;

    __widget_shuangpin_kind = gtk_drop_down_new_from_strings (kinds);
    gtk_widget_set_hexpand (__widget_shuangpin_kind, TRUE);
    gtk_box_append (GTK_BOX (hbox), __widget_shuangpin_kind);

    __widget_shuangpin_code_command = gtk_button_new_with_label (_("Show ..."));
    gtk_box_append (GTK_BOX (hbox), __widget_shuangpin_code_command);

    add_toggle_buttons (vbox2, __gbk_setup);

    // Connect all signals.
    g_signal_connect (__widget_quanpin_setup, "toggled",
                      G_CALLBACK (on_shuangpin_toggled), NULL);
    g_signal_connect (__widget_shuangpin_setup, "toggled",
                      G_CALLBACK (on_shuangpin_toggled), NULL);
    g_signal_connect (__widget_shuangpin_kind, "notify::selected",
                      G_CALLBACK (on_shuangpin_kind_changed), NULL);
    g_signal_connect (__widget_shuangpin_code_command, "clicked",
                      G_CALLBACK (on_show_shuangpin_code_clicked), NULL);
}

/*
vi:ts=4:nowrap:expandtab
*/
