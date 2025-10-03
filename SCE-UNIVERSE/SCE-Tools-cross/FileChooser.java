import javax.swing.*;
import java.io.File;

public class FileChooser {
    // JNI 可调用的静态方法
    public static String choosePath() {
        JFileChooser chooser = new JFileChooser();
        chooser.setFileSelectionMode(JFileChooser.FILES_AND_DIRECTORIES);
        int result = chooser.showOpenDialog(null);
        if (result == JFileChooser.APPROVE_OPTION) {
            File selected = chooser.getSelectedFile();
            return selected.getAbsolutePath();
        } else {
            return "";
        }
    }
    // main 方法用于测试
    public static void main(String[] args) {
        String path = choosePath();
        System.out.println(path);
    }
}
