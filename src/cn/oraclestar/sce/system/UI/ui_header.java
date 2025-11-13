package cn.oraclestar.sce.system.UI;

import java.util.List;

abstract public class ui_header {
    private static List<Tiles> ariticle;
    private static boolean isBuild = false;
    private static Tiles article;
    private static char listPrefix = 'a';
    private static int buildLine = 0;
    abstract protected void post(String textContent, rgb color);
    abstract protected boolean build();
}
