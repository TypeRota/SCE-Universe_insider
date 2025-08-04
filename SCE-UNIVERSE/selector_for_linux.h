#include <gtk/gtk.h>
#include <iostream>

int selector_linux(int argc, char *argv[]) {
    gtk_init(&argc, &argv);
    
    // 创建文件选择对话框
    GtkWidget *dialog = gtk_file_chooser_dialog_new(
        "选择文件",
        nullptr,
        GTK_FILE_CHOOSER_ACTION_OPEN,
        "_取消", GTK_RESPONSE_CANCEL,
        "_打开", GTK_RESPONSE_ACCEPT,
        nullptr
    );

    gint res = gtk_dialog_run(GTK_DIALOG(dialog));
    std::string filename;

    if (res == GTK_RESPONSE_ACCEPT) {
        char *fname = gtk_file_chooser_get_filename(GTK_FILE_CHOOSER(dialog));
        filename = fname;
        g_free(fname);
    }

    gtk_widget_destroy(dialog);
    
    // 处理事件队列
    while (gtk_events_pending()) gtk_main_iteration();
    
    if (!filename.empty()) {
        std::cout << "已选择文件: " << filename << std::endl;
    } else {
        std::cout << "未选择文件" << std::endl;
    }
    
    return 0;
}