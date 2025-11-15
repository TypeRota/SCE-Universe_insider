package cn.oraclestar.sce.system.router;

import java.util.Map;

public class core extends PageManager {
    public short run() throws Exception{
        short nextPage = pages.CURRENT;
        while (nextPage == pages.CURRENT){
            _ui.cls();
            _ui.reset();
            buildPage();
            _ui.run();
            String input = _ui.getUserInput();
            //TODO return has some bugs
            nextPage = handlePageInput(input);

            System.out.printf(String.valueOf( nextPage));
            System.exit(0);
        }
        return nextPage;
    }
    
    public void setInitialPage(short id){
        if (_pages.containsKey(id)){
            _currentPage = id;
        }
        else 
        {
            // 如果指定的页面不存在，则设置为退出状态
            _currentPage = pages.EXIT;
        }
    }
    public void start() throws Exception{
        if(_currentPage == pages.EXIT){
            return;
        }
        while (_currentPage != pages.EXIT){
            while (true) {
                pageheader page = _pages.get(_currentPage); // 等同于 _pages.find(...)
                if (page == null) {                       // 等同于 it == _pages.end()
                    break;
                }
                short nextPage = page.run();              // 调用页面的 run()
                _currentPage = nextPage;
            }
        }
    }
}
