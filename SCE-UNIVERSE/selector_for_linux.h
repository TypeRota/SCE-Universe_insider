#pragma once
#include <gtk/gtk.h>
#include <iostream>
#include <string>
#include <glib.h> 

std::wstring select_file_linux(const std::string& file_extension) {
    if (!gtk_init_check(nullptr, nullptr)) {
        std::cerr << "无法初始化GTK" << std::endl;
        return L"";
    }
    
    GtkWidget *dialog = gtk_file_chooser_dialog_new(
        "选择文件",
        nullptr,
        GTK_FILE_CHOOSER_ACTION_OPEN,
        "_取消", GTK_RESPONSE_CANCEL,
        "_打开", GTK_RESPONSE_ACCEPT,
        nullptr
    );
    
    if (!file_extension.empty()) {
        GtkFileFilter *filter = gtk_file_filter_new();
        std::string filter_name;
        
        if (file_extension[0] == '.') {
            filter_name = file_extension.substr(1) + " 文件";
        } else {
            filter_name = file_extension + " 文件";
        }
        
        std::string pattern = "*" + file_extension;
        
        gtk_file_filter_set_name(filter, filter_name.c_str());
        gtk_file_filter_add_pattern(filter, pattern.c_str());
        gtk_file_chooser_add_filter(GTK_FILE_CHOOSER(dialog), filter);
    }
    
    GtkFileFilter *all_filter = gtk_file_filter_new();
    gtk_file_filter_set_name(all_filter, "所有文件");
    gtk_file_filter_add_pattern(all_filter, "*");
    gtk_file_chooser_add_filter(GTK_FILE_CHOOSER(dialog), all_filter);
    
    // std::wstring result;
    // if (gtk_dialog_run(GTK_DIALOG(dialog)) == GTK_RESPONSE_ACCEPT) {
    //     char *filename = gtk_file_chooser_get_filename(GTK_FILE_CHOOSER(dialog));
    //     if (filename) {
    //         glong items_written = 0;
    //         glong items_read = 0;
    //         GError *error = nullptr;
    
    //         gunichar2 *utf16 = g_utf8_to_utf16(
    //             filename, 
    //             -1, 
    //             &items_read, 
    //             &items_written, 
    //             &error
    //         );
    
    //         if (utf16) {
    //             wchar_t *wstr = reinterpret_cast<wchar_t*>(utf16);
    //             result = wstr;
    //             g_free(utf16);
    //         } else if (error) {
    //             std::cerr << "编码转换错误: " << error->message << std::endl;
    //             g_error_free(error);
    //         }
    //         g_free(filename);
    //     }
    // }
    std::wstring result;
    if (gtk_dialog_run(GTK_DIALOG(dialog)) == GTK_RESPONSE_ACCEPT) {
        char *filename = gtk_file_chooser_get_filename(GTK_FILE_CHOOSER(dialog));
        if (filename) {
            try {
                // 使用标准库转换 UTF-8 到 wstring
                std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;
                result = converter.from_bytes(filename);
            } catch (const std::range_error& e) {
                std::cerr << "编码转换错误: " << e.what() << std::endl;
            }
            g_free(filename);
        }
    }
    gtk_widget_destroy(dialog);
    
    while (gtk_events_pending()) gtk_main_iteration();
    
    return result;
}