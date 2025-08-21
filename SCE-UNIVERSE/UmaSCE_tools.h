#pragma once
///////////////////////////////////
// tools.h   SCE功能核心         //
// 1.资源管理                    //
// 2.debug                       //
// 3.错误处理                    //
// 4.初始化                      //
///////////////////////////////////
// Developer:xingguangcuican6666 //
///////////////////////////////////
#include <ios>
#include <string>
#include<filesystem>
#include "umaSCE_Setting.h"
#include "umaSCE_UI.h"
#ifdef _WIN32
#define CLS "cls"
#else
#define CLS "clear"
#endif // _WIN32
#include "json.hpp"
#include <fstream>
#include <cstring>
#include "umaSCE_Main.h"
#include <iostream>
#ifdef _WIN32
#include <commdlg.h>
#include <windows.h>
#include <shlobj.h>
#endif
#include <filesystem>
#ifdef _WIN32
#include <direct.h>
#endif
using namespace std;
using json = nlohmann::json;    
//UmaSCE_Main runtime;
namespace umaColor = umaSCE_main::umaSCE_ui::color;
// 资源读写

// #define ism ifstream
// #define osm ofstream
// #define isetp i("../assets/setting",ios_base::binary)
// #define jsetp j("../assets/setting",ios_base::binary)
// #define ksetp k("../assets/setting",ios_base::binary)
// #define osetp o("../assets/setting",ios_base::binary)
// #define iresp i("../assets/res",ios_base::binary)
// #define jresp j("../assets/res",ios_base::binary)
// #define kresp k("../assets/res",ios_base::binary)
// #define oresp o("../assets/res",ios_base::binary)

//res-rw
namespace umaSCE_main::umaSCE_tools::Resources{
    class Resocers{
        public:
        bool write(umaSCE_Main runtime){
            filesystem::path filepath = selectFolder();
            uma_backcup umab;
            umab.name = runtime.pushName().c_str();
            // wstring temp = s2ws(runtime.pushName());
            umab.type = runtime.pushType();
            umab.friendshipBonus = runtime.pushRate("friendshipBonus");
            umab.moodEffect = runtime.pushRate("moodEffect");
            umab.traningEffect = runtime.pushRate("traningEffect");
            umab.initalFriendship = runtime.pushRate("initalFriendship");
            umab.specialtyPriority = runtime.pushRate("specialtyPriority");
            umab._friendshipBonus = runtime.pushUnique("friendshipBonus");
            umab._moodEffect = runtime.pushUnique("moodEffect");
            umab._traningEffect = runtime.pushUnique("traningEffect");
            umab._initalFriendship = runtime.pushUnique("initalFriendship");
            umab._specialtyPriority = runtime.pushUnique("specialtyPriority");
            umab.speed = runtime.pushBonus("speed");
            umab.stamina = runtime.pushBonus("stamina");
            umab.power =runtime.pushBonus("power");
            umab.guts =runtime.pushBonus("guts");
            umab.wit=runtime.pushBonus("wit");
            umab.sp = runtime.pushBonus("sp");
            ofstream o(filepath,ios_base::out|ios_base::binary);
            
            o.write((char*)&umab,sizeof(umab));
            if(o){
                return true;
            }
            return false;
        };
        bool read(umaSCE_Main &runtime){
            wstring filepath = selectFile();
            // string filepath = "/usr/share/sce/assets/data/"+filename;
            std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;
            std::string utf8_path = converter.to_bytes(filepath);
            filesystem::path filepath_ = utf8_path;
            ifstream i(filepath_,ios_base::in|ios_base::binary);
            uma_backcup umab;
            i.read((char*)&umab,sizeof(umab));
            if(i){
                runtime.getName(umab.name);
                runtime.getType(umab.type);
                runtime.getRate("friendshipBonus",umab.friendshipBonus);
                runtime.getRate("moodEffect",umab.moodEffect);
                runtime.getRate("traningEffect",umab.traningEffect);
                runtime.getRate("initalFriendship",umab.initalFriendship);
                runtime.getRate("specialtyPriority",umab.specialtyPriority);
                runtime.getUnique("friendshipBonus",umab._friendshipBonus);
                runtime.getUnique("moodEffect",umab._moodEffect);
                runtime.getUnique("traningEffect",umab._traningEffect);
                runtime.getUnique("initalFriendship",umab._initalFriendship);
                runtime.getUnique("specialtyPriority",umab._specialtyPriority);
                runtime.getBonus("speed",umab.speed);
                runtime.getBonus("stamina",umab.stamina);
                runtime.getBonus("power",umab.power);
                runtime.getBonus("guts",umab.guts);
                runtime.getBonus("wit",umab.wit);
                runtime.getBonus("sp",umab.sp);
                return true;
            }
            return false;
        };
        private:
        std::wstring s2ws(const std::string& str) {
            using convert_type = std::codecvt_utf8<wchar_t>;
            std::wstring_convert<convert_type, wchar_t> converter;
            return converter.from_bytes(str);
        };
        struct uma_backcup{
            const char* name = "";
            short type = 0;
            //友情加成
            unsigned short friendshipBonus = 0;
            //干劲加成
            unsigned short moodEffect = 0;
            //训练加成
            unsigned short traningEffect = 0;
            //初期羁绊
            unsigned short initalFriendship = 0;
            //得意率
            unsigned short specialtyPriority = 0;

            //友情加成
            unsigned short _friendshipBonus = 0;
            //干劲加成
            unsigned short _moodEffect = 0;
            //训练加成
            unsigned short _traningEffect = 0;
            //初期羁绊
            unsigned short _initalFriendship = 0;
            //得意率
            unsigned short _specialtyPriority = 0;

            unsigned short speed = 0;
			unsigned short stamina = 0;
			unsigned short power = 0;
			unsigned short guts = 0;
			unsigned short wit = 0;
			unsigned short sp = 0;

        };
    };
};
// model sideload
namespace umaSCE_main::umaSCE_tools::model {
template<typename... Args>
inline std::string mix_string(Args&&... args) {
    std::string result;
    (result.append(std::forward<Args>(args)), ...);
    return result;
};
class model {
  public:
    bool check_model(string modelname){
        ifstream i(modelname);
        if(!i){
            ui.reset();
            ui.insertText(mix_string("× 发生错误： ",modelname," 模型文件不存在！ ×"),umaColor::RED);
            return 1;
        };
        char temp_char;int line = 1; int column = 1; int column_important = 1;
        bool enter_line=0;string lltemp_word;string ltemp_word; string temp_word;
        string temp_line; bool at_catch=0;int found_error=0;int error_line=0;int error_column=0;
        string error_line_in;bool word_end=0;
        int at_import=0;int at_name=0;int at_by=0;int at_eof=0;
        string error_show;
        while(i.get(temp_char)){
            //cout << "Now at " << line << "," << column << ":" << temp_char << endl;
            if(temp_char=='\n'){
                enter_line=1;
                if(at_catch){
                    if(temp_word=="import"){
                        error_line=line;
                        error_column=column;
                        error_line_in=temp_line;
                        column_important=column+1;
                        at_catch=0;

                        detail_print(modelname,error_line,error_column+2,column_important,error_line_in,"E","无效声明");
                        ui.reset();
                        ui.insertText("UmaSCE_Build ECheckPoint:0x0001",umaColor::DEFAULT);
                        ui.run();
                        ui.reset();
                    }
                    else if(temp_word=="name"){
                        error_line=line;
                        error_column=column;
                        error_line_in=temp_line;
                        column_important=column+1;
                        at_catch=0;
                        detail_print(modelname,error_line,error_column+2,column_important,error_line_in,"E","未找到有效字符串");
                        ui.reset();
                        ui.insertText("UmaSCE_Build ECheckPoint:0x0002",umaColor::DEFAULT);
                        ui.run();
                        ui.reset();
                    }
                    else if(temp_word=="by"){
                        error_line=line;
                        error_column=column;
                        error_line_in=temp_line;
                        column_important=column+1;
                        at_catch=0;
                        detail_print(modelname,error_line,error_column+2,column_important,error_line_in,"E","未找到有效字符串");
                        ui.reset();
                        ui.insertText("UmaSCE_Build ECheckPoint:0x0003",umaColor::DEFAULT);
                        ui.run();
                        ui.reset();
                    }
                    else if(temp_word=="eof"){
                        return 0;
                    }
                    else
                    {
                        //error_line_in=temp_line;
                        //at_catch=0;
                        //detail_print(modelname,error_line,error_column,column_important,error_line_in,"E","未找到有效字符串");
                        error_line=line;
                        error_column=column;
                        error_line_in=temp_line;
                        at_catch=0;
                        detail_print(modelname,error_line,error_column+2,column+1,error_line_in,"E","未找到有效字符串");
                        ui.reset();
                        ui.insertText("UmaSCE_Build ECheckPoint:0x0004",umaColor::DEFAULT);
                        ui.run();
                        ui.reset();
                        at_import=0;
                    }
                    
                }
                if(at_import && found_error){
                    at_import=0;
                    found_error=1;
                    error_line=line;
                    error_show="太多的参数，只接受一个参数，但是找到了两个";
                } else if(at_import && !found_error){
                    if(temp_word!="base_val"){
                        column_important=column_important+1;
                        error_column=column;
                        error_line=line;
                        error_line_in=temp_line;
                        error_show="未找到子模块";
                        found_error=1;
                        at_import=0;
                    }
                    else{
                        at_import=0;
                    }
                }
            }
            if(temp_char==' '){
                word_end=1;
                if(at_catch){
                    if(temp_word!="import" && temp_word!="name" && temp_word!="by" && temp_word!="eof")
                    {
                        found_error=1;
                        error_column=column-1;
                        at_catch=0;
                        error_line=line;
                        error_column=column;
                    }else if(temp_word=="import")
                    {
                        at_import=1;
                        at_catch=0;
                        column_important=column+1;

                    }
                    else if(temp_word=="name")
                    {
                        at_name=1;
                        at_catch=0;
                        column_important=column+1;

                    }
                    else if(temp_word=="by")
                    {
                        at_by=1;
                        at_catch=0;
                        column_important=column+1;

                    }
                    else if(temp_word=="eof")
                    {
                        at_eof=1;
                        at_catch=0;
                        column_important=column+1;

                    }
                }
                if(at_import){
                    column_important=column;
                }
            }
            if(temp_char=='@'&& !at_catch){
                at_catch=1;
                column_important=column;
            }

            if(found_error && temp_char=='\n'){
                if(error_show=="")
                {
                    error_line_in=temp_line;
                    detail_print(modelname,error_line,error_column,column_important,error_line_in,"E","无效声明");
                    found_error=0;
                    ui.reset();
                    ui.insertText("UmaSCE_Build ECheckPoint:0x0005",umaColor::DEFAULT);
                    ui.run();
                    ui.reset();
                }
                else {
                    error_line_in=temp_line;
                    detail_print(modelname,error_line,error_column,column_important,error_line_in,"E",error_show);
                    found_error=0; 
                    ui.reset();
                    ui.insertText("UmaSCE_Build ECheckPoint:0x0006",umaColor::DEFAULT);
                    ui.run();
                    ui.reset();
                    error_show="";
                }
            };
            if(enter_line){
                enter_line=0;
                line++;
                column=0;
                temp_line="";
                temp_word="";
                ltemp_word="";
                lltemp_word="";
            }
            else{
                temp_line+=string(1,temp_char);
            }
            if(word_end){
                lltemp_word=ltemp_word;
                ltemp_word=temp_word;
                temp_word="";
                word_end=0;
            }
            else if(temp_char!='@'&& temp_char!='\n'){
                temp_word+=string(1,temp_char);
            }
            column++;
        }
    };
    void load_base(string name){
        if(name=="base_val"){
            //请求用户输入值
        }
    }
  private:
    // umaSCE_main::old_umaSCE_ui::UmaSCE_UI ui;
    umaSCE_main::umaSCE_ui::umaSCE_UI ui;
    void _pause(){
      #ifdef _WIN32
      system("pause > nul");
      #endif
      #ifdef __unix__
      system("read -n 1");
      #endif
    }
    void detail_print(string modelname, int line, int column,int column_important,string line_in,string errortype,string show)
    {
        int x_show=0;
        if(errortype=="E"){
            ui.insertText(mix_string("× 在加载模型"+modelname+"时发生错误：",show," ×"),umaColor::RED);
            ui.insertText("错误可能发生在"+modelname+":("+to_string(line)+","+to_string(column_important)+")",umaColor::DEFAULT);
        }

        string line_temp=to_string(line);
        size_t line_form=line_temp.length();
        ui.run();
        ui.reset();
        while(x_show<4-line_form){
          ui.insertSpan(" ");
          x_show++;
        }
        ui.insertSpan(to_string(line),umaColor::BLUE);
        ui.insertSpan("| ",fmt::rgb(128,0,128));
        //char temp_char_a;



        ui.insertSpan(line_in+"\n",umaColor::DEFAULT);
        //ui.print_retrack(4);
        ui.insertSpan("    ",4);
        ui.insertSpan("| ",fmt::rgb(128,0,128));
        x_show=1;
        int e_line_length=(column)-column_important;
        while(x_show<column_important){
          ui.insertSpan(" ",1);
          x_show++;
        };
        x_show=0;
        while(x_show<e_line_length){
          ui.insertSpan("^",umaColor::GREEN);
          x_show++;
        };
        ui.insertSpan(" ",1);
        x_show=1;
        //ui.print_retrack(4);
        ui.insertSpan("\n");
        ui.insertSpan("    ");
        ui.insertSpan("| ",fmt::rgb(128,0,128));
        while(x_show<column_important){
          ui.insertSpan(" ",1);
          x_show++;
        };
        ui.insertSpan("(here)\n",umaColor::YELLOW);
        ui.insertText("<等待其他工作完成>",umaColor::DEFAULT);
        ui.run();
    }
  

};

};
//设置读写
//namespace umaSCE_main::umaSCE_tools::Settings{
//   class Setting_rw {
//       //Windows
//       #ifdef _WIN32
//       bool read(umaSCE_main::umaSCE_setting::umaSCE_Setting runtime){
//           wstring wfilepath = selectFile();
//           std::ifstream i;
//           filesystem::path filepath = wfilepath;
//           i.open(filepath,ios_base::binary|ios_base::in);
//           i.read((char*)&runtime,sizeof(runtime));
//           if(!i){
//               return false;
//           } else if (i){
//               return true;
//           };
//       };
//       bool write(umaSCE_main::umaSCE_setting::umaSCE_Setting runtime){
//           wstring wfilepath = L"./Assets/Conf/Settings.umaSCE_settings"
//           filesystem::path filepath = wfilepath;
//           ofstream o(filepath,ios_base::out|ios_base::binary);
//           o.write((char*)&runtime, sizeof(runtime));
//           if(!o){
//               return false;
//           }else if (o){
//               return true;
//           }
//       }
//       #else
//       //Linux
//       bool read(umaSCE_main::umaSCE_setting::umaSCE_Setting runtime,string filepath){
//           //setting page
//           std::ifstream i;
//           i.open(filepath,ios_base::binary|ios_base::in);
//           i.read((char*)&runtime,sizeof(runtime));
//           if(!i){
//               return false;
//           } else if (i){
//               return true;
//           };
//       };
//       bool write(umaSCE_main::umaSCE_setting::umaSCE_Setting runtime,string filepath){
//           //setting page
//           std::ofstream o;
//           o.open(filepath,ios_base::binary|ios_base::out);
//           o.write((char*)&runtime,sizeof(runtime));
//           if(!o){
//               return false;
//           } else if (o){
//               return true;
//           };
//       };
//       
//       #endif
//   };
//};

#ifdef _WIN32
//调用WindowsAPI读取文件
std::wstring selectFile() {
    OPENFILENAME ofn;
    // 使用 wchar_t 类型的缓冲区来存储宽字符路径
    wchar_t szFile[MAX_PATH] = { 0 };

    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = NULL;
    ofn.lpstrFile = szFile;
    ofn.lpstrFile[0] = L'\0'; // 使用宽字符空终止符
    ofn.nMaxFile = sizeof(szFile) / sizeof(wchar_t); // 缓冲区大小按宽字符数计算
    // 使用 L 前缀将字符串字面量转换为宽字符
    ofn.lpstrFilter = L"支援卡文件\0*.umaSCE_Data\0所有文件\0*.*\0";
    ofn.nFilterIndex = 1;
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR;

    if (GetOpenFileName(&ofn) == TRUE) {
        return std::wstring(ofn.lpstrFile); // 返回 std::wstring
    }
    else {
        return L"";
    }
}

std::wstring selectFile(const std::wstring& defaultPath) {
    OPENFILENAME ofn;
    wchar_t szFile[MAX_PATH] = { 0 };

    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = NULL;
    ofn.lpstrFile = szFile;
    ofn.lpstrFile[0] = L'\0';
    ofn.nMaxFile = sizeof(szFile) / sizeof(wchar_t);
    ofn.lpstrFilter = L"支援卡文件\0*.umaSCE_Data\0所有文件\0*.*\0";
    ofn.nFilterIndex = 1;
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR;

    if (!defaultPath.empty()) {
        ofn.lpstrInitialDir = defaultPath.c_str();
    }

    if (GetOpenFileName(&ofn)) {
        return std::wstring(ofn.lpstrFile);
    }
    else {
        return L"";
    }
}

std::wstring selectFolder()
{
    BROWSEINFO bi = { 0 };
    bi.lpszTitle = L"请选择文件夹";
    bi.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE;

    LPITEMIDLIST pidl = SHBrowseForFolder(&bi);
    if (pidl != nullptr)
    {
        wchar_t folderPath[MAX_PATH] = { 0 };
        SHGetPathFromIDList(pidl, folderPath);

        // 释放内存
        CoTaskMemFree(pidl);

        return std::wstring(folderPath);
    }

    return L"";
}

//获取文档文件夹地址
std::wstring GetUserDocumentsFolder() {
    PWSTR pszPath = nullptr;
    if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_Documents, 0, NULL, &pszPath))) {
        std::wstring docsPath(pszPath);
        CoTaskMemFree(pszPath); // 释放内存
        return docsPath;
    }
    return L""; // 失败时返回空字符串
}

//调用WindowsAPI控制窗口大小
void setWindowSize(int height, int width)
{
    HWND hwnd = GetConsoleWindow();
    //Sleep(10);
    HWND owner = GetWindow(hwnd, GW_OWNER);
    if (owner == NULL) {
        // Windows 10
        SetWindowPos(hwnd, nullptr, 0, 0, width, height, SWP_NOZORDER | SWP_NOMOVE);
    }
    else {
        // Windows 11
        SetWindowPos(owner, nullptr, 0, 0, width, height, SWP_NOZORDER | SWP_NOMOVE);
    }
}
#endif

bool openWebPage(const std::string& url) 
{
    std::string command;

#ifdef _WIN32
    command = "start " + url;
#elif __APPLE__
    command = "open " + url;
#else
    return false;
#endif
    std::system(command.c_str());
    return true;
}