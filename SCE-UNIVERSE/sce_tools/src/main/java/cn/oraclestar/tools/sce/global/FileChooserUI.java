package cn.oraclestar.tools.sce.global;

import javax.swing.*;
import java.awt.*;
import java.io.File;

public class FileChooserUI {
    /**
     * 显示文件选择对话框
     * @param parent 父窗口，可以为null
     * @param defaultDir 默认文件夹路径，可以为null
     * @return 选中的文件路径，未选择返回null
     */
    public static String chooseFile(Component parent, String defaultDir) {
        JFileChooser fileChooser = new JFileChooser();
        fileChooser.setFileSelectionMode(JFileChooser.FILES_ONLY);
        if (defaultDir != null) {
            fileChooser.setCurrentDirectory(new java.io.File(defaultDir));
        }
        int result = fileChooser.showOpenDialog(parent);
        if (result == JFileChooser.APPROVE_OPTION) {
            java.io.File selected = fileChooser.getSelectedFile();
            return selected != null ? selected.getAbsolutePath() : null;
        }
        return null;
    }

    /**
     * 显示文件夹选择对话框
     * @param parent 父窗口，可以为null
     * @param defaultDir 默认文件夹路径，可以为null
     * @return 选中的文件夹路径，未选择返回null
     */
    public static String chooseDirectory(Component parent, String defaultDir) {
        JFileChooser dirChooser = new JFileChooser();
        dirChooser.setFileSelectionMode(JFileChooser.DIRECTORIES_ONLY);
        if (defaultDir != null) {
            dirChooser.setCurrentDirectory(new java.io.File(defaultDir));
        }
        int result = dirChooser.showOpenDialog(parent);
        if (result == JFileChooser.APPROVE_OPTION) {
            java.io.File selected = dirChooser.getSelectedFile();
            return selected != null ? selected.getAbsolutePath() : null;
        }
        return null;
    }
}
