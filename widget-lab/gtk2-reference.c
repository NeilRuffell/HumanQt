/* SPDX-License-Identifier: GPL-3.0-or-later
 * Native GTK2 reference fixture. No imitation artwork or Qt rendering. */
#include <gtk/gtk.h>
#include <string.h>

static void pack(GtkWidget *box, GtkWidget *widget)
{
    gtk_box_pack_start(GTK_BOX(box), widget, FALSE, FALSE, 3);
}
static GtkWidget *row(GtkWidget *box)
{
    GtkWidget *r=gtk_hbox_new(FALSE,6);
    pack(box,r);
    return r;
}
static void menu_item(GtkWidget *menu,const char *label)
{
    gtk_menu_shell_append(GTK_MENU_SHELL(menu),gtk_menu_item_new_with_label(label));
}
int main(int argc,char **argv)
{
    if (argc!=2) {
        g_printerr("Usage: gtk2-reference /absolute/path/to/gtkrc\n");
        return 2;
    }
    gtk_rc_set_default_files((gchar *[]){argv[1],NULL});
    gtk_init(&argc,&argv);
    GtkWidget *window=gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window),"Maverick Ambiance — GTK2 reference");
    gtk_window_set_default_size(GTK_WINDOW(window),680,600);
    g_signal_connect(window,"destroy",G_CALLBACK(gtk_main_quit),NULL);
    GtkWidget *root=gtk_vbox_new(FALSE,0);
    gtk_container_add(GTK_CONTAINER(window),root);
    GtkWidget *bar=gtk_menu_bar_new();
    GtkWidget *file=gtk_menu_item_new_with_label("File");
    GtkWidget *menu=gtk_menu_new();
    menu_item(menu,"New"); menu_item(menu,"Open"); menu_item(menu,"Save");
    gtk_menu_shell_append(GTK_MENU_SHELL(menu),gtk_separator_menu_item_new());
    menu_item(menu,"Quit");
    gtk_menu_item_set_submenu(GTK_MENU_ITEM(file),menu);
    gtk_menu_shell_append(GTK_MENU_SHELL(bar),file);
    menu_item(bar,"Edit"); menu_item(bar,"States");
    pack(root,bar);
    GtkWidget *toolbar=gtk_toolbar_new();
    gtk_toolbar_set_style(GTK_TOOLBAR(toolbar),GTK_TOOLBAR_ICONS);
    gtk_toolbar_insert(GTK_TOOLBAR(toolbar),gtk_tool_button_new_from_stock(GTK_STOCK_NEW),-1);
    gtk_toolbar_insert(GTK_TOOLBAR(toolbar),gtk_tool_button_new_from_stock(GTK_STOCK_OPEN),-1);
    gtk_toolbar_insert(GTK_TOOLBAR(toolbar),gtk_tool_button_new_from_stock(GTK_STOCK_SAVE),-1);
    pack(root,toolbar);
    GtkWidget *body=gtk_vbox_new(FALSE,6);
    gtk_container_set_border_width(GTK_CONTAINER(body),8);
    gtk_box_pack_start(GTK_BOX(root),body,TRUE,TRUE,0);
    GtkWidget *buttons=row(body);
    GtkWidget *normal=gtk_button_new_with_label("Normal");
    GtkWidget *toggle=gtk_toggle_button_new_with_label("Toggle");
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(toggle),TRUE);
    GtkWidget *disabled=gtk_button_new_with_label("Disabled");
    gtk_widget_set_sensitive(disabled,FALSE);
    GtkWidget *def=gtk_button_new_with_label("Default");
    GtkWidget *items[]={normal,toggle,disabled,def};
    for (guint i=0;i<G_N_ELEMENTS(items);i++)
        gtk_box_pack_start(GTK_BOX(buttons),items[i],TRUE,TRUE,0);
    gtk_widget_set_can_default(def,TRUE);
    gtk_widget_grab_default(def);
    GtkWidget *entry=gtk_entry_new();
    gtk_entry_set_text(GTK_ENTRY(entry),"Editable text");
    pack(body,entry);
    GtkWidget *password=gtk_entry_new();
    gtk_entry_set_text(GTK_ENTRY(password),"password");
    gtk_entry_set_visibility(GTK_ENTRY(password),FALSE);
    pack(body,password);
    GtkWidget *combos=row(body);
    GtkWidget *combo=gtk_combo_box_new_text();
    gtk_combo_box_append_text(GTK_COMBO_BOX(combo),"First option");
    gtk_combo_box_append_text(GTK_COMBO_BOX(combo),"Second option");
    gtk_combo_box_set_active(GTK_COMBO_BOX(combo),0);
    pack(combos,combo);
    GtkWidget *editable=gtk_combo_box_entry_new_text();
    gtk_combo_box_append_text(GTK_COMBO_BOX(editable),"Editable option");
    gtk_combo_box_set_active(GTK_COMBO_BOX(editable),0);
    pack(combos,editable);
    GtkWidget *spin=gtk_spin_button_new_with_range(0,100,1);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(spin),42);
    pack(combos,spin);
    GtkWidget *checks=row(body);
    GtkWidget *check=gtk_check_button_new_with_label("Checked");
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(check),TRUE);
    pack(checks,gtk_check_button_new_with_label("Unchecked")); pack(checks,check);
    GtkWidget *mixed=gtk_check_button_new_with_label("Mixed");
    gtk_toggle_button_set_inconsistent(GTK_TOGGLE_BUTTON(mixed),TRUE);
    pack(checks,mixed);
    GtkWidget *radios=row(body);
    GtkWidget *radio=gtk_radio_button_new_with_label(NULL,"Selected");
    pack(radios,radio);
    pack(radios,gtk_radio_button_new_with_label_from_widget(GTK_RADIO_BUTTON(radio),"Unselected"));
    GtkWidget *scale=gtk_hscale_new_with_range(0,100,1);
    gtk_scale_set_draw_value(GTK_SCALE(scale),FALSE);
    gtk_range_set_value(GTK_RANGE(scale),45);
    pack(body,scale);
    GtkWidget *progress=gtk_progress_bar_new();
    gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(progress),0.45);
    pack(body,progress);
    GtkAdjustment *adjust=GTK_ADJUSTMENT(gtk_adjustment_new(45,0,100,1,10,15));
    pack(body,gtk_hscrollbar_new(adjust));
    GtkWidget *book=gtk_notebook_new();
    gtk_notebook_append_page(GTK_NOTEBOOK(book),gtk_label_new("Notebook content"),gtk_label_new("General"));
    gtk_notebook_append_page(GTK_NOTEBOOK(book),gtk_label_new("Advanced content"),gtk_label_new("Advanced"));
    GtkListStore *store=gtk_list_store_new(3,G_TYPE_STRING,G_TYPE_STRING,G_TYPE_STRING);
    const gchar *rows[][3]={{"Documents","Folder","Today"},{"Downloads","Folder","Yesterday"},
        {"Example.txt","4 KiB","Today"},{"Pictures","Folder","Yesterday"}};
    for (guint i=0;i<G_N_ELEMENTS(rows);++i) {
        GtkTreeIter iter;
        gtk_list_store_append(store,&iter);
        gtk_list_store_set(store,&iter,0,rows[i][0],1,rows[i][1],2,rows[i][2],-1);
    }
    GtkWidget *tree=gtk_tree_view_new_with_model(GTK_TREE_MODEL(store));
    g_object_unref(store);
    const gchar *headings[]={"Name","Size / type","Modified"};
    for (gint i=0;i<3;++i) {
        GtkTreeViewColumn *col=gtk_tree_view_column_new_with_attributes(headings[i],gtk_cell_renderer_text_new(),"text",i,NULL);
        gtk_tree_view_column_set_resizable(col,TRUE);
        gtk_tree_view_column_set_clickable(col,TRUE);
        gtk_tree_view_column_set_sort_column_id(col,i);
        gtk_tree_view_column_set_expand(col,TRUE);
        gtk_tree_view_append_column(GTK_TREE_VIEW(tree),col);
    }
    gtk_tree_view_set_rules_hint(GTK_TREE_VIEW(tree),TRUE);
    GtkWidget *scroll=gtk_scrolled_window_new(NULL,NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scroll),GTK_POLICY_AUTOMATIC,GTK_POLICY_AUTOMATIC);
    gtk_container_add(GTK_CONTAINER(scroll),tree);
    gtk_notebook_append_page(GTK_NOTEBOOK(book),scroll,gtk_label_new("List view"));
    /* Same ordinary tab states and orientation layout as the Qt fixture. */
    GtkWidget *notebooks=gtk_table_new(2,2,TRUE);
    gtk_table_set_row_spacings(GTK_TABLE(notebooks),6);
    gtk_table_set_col_spacings(GTK_TABLE(notebooks),6);
    gtk_container_set_border_width(GTK_CONTAINER(notebooks),6);
    const GtkPositionType positions[]={GTK_POS_TOP,GTK_POS_BOTTOM,GTK_POS_LEFT,GTK_POS_RIGHT};
    const gchar *names[]={"Top","Bottom","Left","Right"};
    for (guint i=0;i<G_N_ELEMENTS(positions);++i) {
        GtkWidget *group=gtk_vbox_new(FALSE,4);
        GtkWidget *heading=gtk_label_new(names[i]);
        gtk_misc_set_alignment(GTK_MISC(heading),0.0,0.5);
        gtk_box_pack_start(GTK_BOX(group),heading,FALSE,FALSE,0);
        GtkWidget *comparison=gtk_notebook_new();
        gtk_notebook_set_tab_pos(GTK_NOTEBOOK(comparison),positions[i]);
        gtk_notebook_append_page(GTK_NOTEBOOK(comparison),gtk_label_new("General content"),gtk_label_new("General"));
        gtk_notebook_append_page(GTK_NOTEBOOK(comparison),gtk_label_new("Advanced content"),gtk_label_new("Advanced"));
        gtk_box_pack_start(GTK_BOX(group),comparison,TRUE,TRUE,0);
        gtk_table_attach_defaults(GTK_TABLE(notebooks),group,i%2,i%2+1,i/2,i/2+1);
    }
    gtk_notebook_append_page(GTK_NOTEBOOK(book),notebooks,gtk_label_new("GTK2 Notebooks"));
    /* Application-independent surface comparison, using only real GTK2 widgets. */
    GtkWidget *surfaces=gtk_vbox_new(FALSE,4);
    GtkWidget *surface_toolbar=gtk_toolbar_new();
    gtk_toolbar_set_style(GTK_TOOLBAR(surface_toolbar),GTK_TOOLBAR_TEXT);
    gtk_toolbar_insert(GTK_TOOLBAR(surface_toolbar),gtk_tool_button_new(NULL,"New"),-1);
    gtk_toolbar_insert(GTK_TOOLBAR(surface_toolbar),gtk_tool_button_new(NULL,"Open"),-1);
    gtk_toolbar_insert(GTK_TOOLBAR(surface_toolbar),gtk_separator_tool_item_new(),-1);
    GtkToolItem *surface_toggle=gtk_toggle_tool_button_new();
    gtk_tool_button_set_label(GTK_TOOL_BUTTON(surface_toggle),"Toggle");
    gtk_toggle_tool_button_set_active(GTK_TOGGLE_TOOL_BUTTON(surface_toggle),TRUE);
    gtk_toolbar_insert(GTK_TOOLBAR(surface_toolbar),surface_toggle,-1);
    GtkToolItem *surface_disabled=gtk_tool_button_new(NULL,"Disabled");
    gtk_widget_set_sensitive(GTK_WIDGET(surface_disabled),FALSE);
    gtk_toolbar_insert(GTK_TOOLBAR(surface_toolbar),surface_disabled,-1);
    gtk_box_pack_start(GTK_BOX(surfaces),surface_toolbar,FALSE,FALSE,0);
    GtkWidget *split=gtk_hpaned_new();
    GtkListStore *side_store=gtk_list_store_new(1,G_TYPE_STRING);
    const gchar *side_names[]={"General","Documents","Pictures","Music"};
    for (guint i=0;i<G_N_ELEMENTS(side_names);++i) {
        GtkTreeIter iter;
        gtk_list_store_append(side_store,&iter);
        gtk_list_store_set(side_store,&iter,0,side_names[i],-1);
    }
    GtkWidget *side=gtk_tree_view_new_with_model(GTK_TREE_MODEL(side_store));
    g_object_unref(side_store);
    gtk_tree_view_set_headers_visible(GTK_TREE_VIEW(side),FALSE);
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(side),-1,"Name",gtk_cell_renderer_text_new(),"text",0,NULL);
    GtkTreePath *second=gtk_tree_path_new_from_indices(1,-1);
    gtk_tree_view_set_cursor(GTK_TREE_VIEW(side),second,NULL,FALSE);
    gtk_paned_pack1(GTK_PANED(split),side,FALSE,FALSE);
    GtkWidget *right=gtk_vbox_new(FALSE,4);
    GtkListStore *data_store=gtk_list_store_new(2,G_TYPE_STRING,G_TYPE_STRING);
    const gchar *data_names[]={"Alpha","Beta","Gamma","Delta"};
    for (guint i=0;i<G_N_ELEMENTS(data_names);++i) {
        GtkTreeIter iter;
        gtk_list_store_append(data_store,&iter);
        gtk_list_store_set(data_store,&iter,0,data_names[i],1,"Example",-1);
    }
    GtkWidget *data_tree=gtk_tree_view_new_with_model(GTK_TREE_MODEL(data_store));
    g_object_unref(data_store);
    gtk_tree_view_set_rules_hint(GTK_TREE_VIEW(data_tree),TRUE);
    const gchar *data_headers[]={"Name","Description"};
    for (gint i=0;i<2;++i) {
        GtkTreeViewColumn *col=gtk_tree_view_column_new_with_attributes(data_headers[i],gtk_cell_renderer_text_new(),"text",i,NULL);
        gtk_tree_view_column_set_expand(col,TRUE);
        gtk_tree_view_column_set_resizable(col,TRUE);
        gtk_tree_view_append_column(GTK_TREE_VIEW(data_tree),col);
    }
    gtk_tree_view_set_cursor(GTK_TREE_VIEW(data_tree),second,NULL,FALSE);
    gtk_box_pack_start(GTK_BOX(right),data_tree,TRUE,TRUE,0);
    GtkListStore *icon_store=gtk_list_store_new(2,G_TYPE_STRING,GDK_TYPE_PIXBUF);
    GdkPixbuf *folder=gtk_widget_render_icon(window,GTK_STOCK_DIRECTORY,GTK_ICON_SIZE_DIALOG,NULL);
    for (guint i=0;i<3;++i) {
        GtkTreeIter iter;
        gtk_list_store_append(icon_store,&iter);
        gtk_list_store_set(icon_store,&iter,0,data_names[i],1,folder,-1);
    }
    if (folder) g_object_unref(folder);
    GtkWidget *icons=gtk_icon_view_new_with_model(GTK_TREE_MODEL(icon_store));
    g_object_unref(icon_store);
    gtk_icon_view_set_text_column(GTK_ICON_VIEW(icons),0);
    gtk_icon_view_set_pixbuf_column(GTK_ICON_VIEW(icons),1);
    gtk_icon_view_select_path(GTK_ICON_VIEW(icons),second);
    gtk_tree_path_free(second);
    gtk_widget_set_size_request(icons,-1,76);
    gtk_box_pack_start(GTK_BOX(right),icons,TRUE,TRUE,0);
    gtk_paned_pack2(GTK_PANED(split),right,TRUE,FALSE);
    gtk_paned_set_position(GTK_PANED(split),130);
    gtk_box_pack_start(GTK_BOX(surfaces),split,TRUE,TRUE,0);
    GtkWidget *surface_status=gtk_statusbar_new();
    gtk_statusbar_set_has_resize_grip(GTK_STATUSBAR(surface_status),FALSE);
    gtk_statusbar_push(GTK_STATUSBAR(surface_status),0,"Selected item");
    GtkWidget *surface_scale=gtk_hscale_new_with_range(0,100,1);
    gtk_scale_set_draw_value(GTK_SCALE(surface_scale),FALSE);
    gtk_range_set_value(GTK_RANGE(surface_scale),45);
    GtkWidget *surface_progress=gtk_progress_bar_new();
    gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(surface_progress),0.45);
    gtk_box_pack_start(GTK_BOX(surface_status),surface_scale,TRUE,TRUE,0);
    gtk_box_pack_start(GTK_BOX(surface_status),surface_progress,TRUE,TRUE,0);
    gtk_box_pack_start(GTK_BOX(surfaces),surface_status,FALSE,FALSE,0);
    gtk_notebook_append_page(GTK_NOTEBOOK(book),surfaces,gtk_label_new("GTK2 Surfaces"));

    /* Explicit native shadow requests, not an imitation of any application. */
    GtkWidget *frame_page=gtk_vbox_new(FALSE,6);
    const GtkShadowType shadows[]={GTK_SHADOW_NONE,GTK_SHADOW_IN,GTK_SHADOW_OUT,
                                   GTK_SHADOW_ETCHED_IN,GTK_SHADOW_ETCHED_OUT};
    const gchar *shadow_names[]={"None","In","Out","Etched in","Etched out"};
    GtkWidget *shadow_row=gtk_hbox_new(TRUE,6);
    for (guint i=0;i<G_N_ELEMENTS(shadows);++i) {
        GtkWidget *sample=gtk_frame_new(NULL);
        gtk_frame_set_shadow_type(GTK_FRAME(sample),shadows[i]);
        GtkWidget *label=gtk_label_new(shadow_names[i]);
        gtk_widget_set_size_request(label,-1,36);
        gtk_container_add(GTK_CONTAINER(sample),label);
        gtk_box_pack_start(GTK_BOX(shadow_row),sample,TRUE,TRUE,0);
    }
    pack(frame_page,shadow_row);
    pack(frame_page,gtk_label_new("Scrolled window with inset shadow / viewport without shadow"));
    GtkWidget *frame_split=gtk_hpaned_new();
    for (gint i=0;i<2;++i) {
        GtkWidget *area=gtk_scrolled_window_new(NULL,NULL);
        gtk_scrolled_window_set_shadow_type(GTK_SCROLLED_WINDOW(area),i==0 ? GTK_SHADOW_IN : GTK_SHADOW_NONE);
        GtkWidget *view=gtk_text_view_new();
        gtk_text_buffer_set_text(gtk_text_view_get_buffer(GTK_TEXT_VIEW(view)),"Alpha\nBeta\nGamma",-1);
        gtk_container_add(GTK_CONTAINER(area),view);
        if (i==0) gtk_paned_pack1(GTK_PANED(frame_split),area,TRUE,FALSE);
        else gtk_paned_pack2(GTK_PANED(frame_split),area,TRUE,FALSE);
    }
    gtk_paned_set_position(GTK_PANED(frame_split),300);
    gtk_box_pack_start(GTK_BOX(frame_page),frame_split,TRUE,TRUE,0);
    GtkWidget *embedded_scroll=gtk_scrolled_window_new(NULL,NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(embedded_scroll),GTK_POLICY_ALWAYS,GTK_POLICY_ALWAYS);
    gtk_scrolled_window_set_shadow_type(GTK_SCROLLED_WINDOW(embedded_scroll),GTK_SHADOW_IN);
    GtkWidget *embedded_box=gtk_vbox_new(FALSE,4);
    gtk_widget_set_size_request(embedded_box,750,130);
    pack(embedded_box,gtk_label_new("Embedded viewport with both scrollbars"));
    pack(embedded_box,gtk_entry_new());
    gtk_scrolled_window_add_with_viewport(GTK_SCROLLED_WINDOW(embedded_scroll),embedded_box);
    gtk_box_pack_start(GTK_BOX(frame_page),embedded_scroll,TRUE,TRUE,0);
    gtk_notebook_append_page(GTK_NOTEBOOK(book),frame_page,gtk_label_new("GTK2 Frames"));
    gtk_box_pack_start(GTK_BOX(body),book,TRUE,TRUE,0);
    gtk_widget_show_all(window);
    const gchar *initial_page=g_getenv("AMBIANCE_REFERENCE_PAGE");
    if (initial_page && *initial_page) {
        gint page=-1;
        for (gint i=0;i<gtk_notebook_get_n_pages(GTK_NOTEBOOK(book));++i) {
            GtkWidget *child=gtk_notebook_get_nth_page(GTK_NOTEBOOK(book),i);
            const gchar *label=gtk_notebook_get_tab_label_text(GTK_NOTEBOOK(book),child);
            if (g_strcmp0(label,initial_page)==0) {
                page=i;
                break;
            }
        }
        if (page<0) {
            g_printerr("Unknown GTK2 reference page: %s\n",initial_page);
            return 2;
        }
        gtk_notebook_set_current_page(GTK_NOTEBOOK(book),page);
        if (g_strcmp0(initial_page,"GTK2 Surfaces")==0)
            gtk_widget_grab_focus(data_tree);
        g_print("Selected GTK2 reference page: %s\n",initial_page);
    }
    gtk_widget_ensure_style(normal);
    const char *engine=G_OBJECT_TYPE_NAME(gtk_widget_get_style(normal));
    g_print("GTK2 style type: %s; rc: %s\n",engine,argv[1]);
    const char *expected=g_getenv("AMBIANCE_REFERENCE_ENGINE");
    gchar *maps=NULL;
    if (!g_strrstr(engine,"Murrine") || !expected ||
        !g_file_get_contents("/proc/self/maps",&maps,NULL,NULL) || !strstr(maps,expected)) {
        g_printerr("Reference engine verification failed.\n");
        g_free(maps); return 3;
    }
    g_free(maps);
    g_print("PASS: locally built reference engine mapped\n");
    gtk_main();
    return 0;
}
