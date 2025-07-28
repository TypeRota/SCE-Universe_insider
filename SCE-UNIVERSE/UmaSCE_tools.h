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
#include <string>
#include<filesystem>
#include "UmaSCE_UI.h"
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
namespace umaSCE_main::umaSCE_tools::Resources{};
// model sideload
namespace umaSCE_main::umaSCE_tools::model::old_ui {
class UmaSCE_UI
{
public:
	//1:Red,2:Yellow,3:Green,4:White,5:紫色,6:青色,Another:Default.
	void UIcolor(int color);

	void UIspecific(char spec);
	void UIreset();

	void print_title(string title, int color=0, bool enter=1, char spec=' ');

	void print_text(string text, int color=0, bool enter=1, char spec=' ');
	void print_text(char text, int color = 0, bool enter = 1, char spec = ' ');

	void print_status(int level = 0);

	void print_option(string option, string key, bool is_stuts = 0, int status_level = 3, int color = 4, bool enter = 1, char spec = ' ');

	void print_tip(string tip, int color=0, bool enter=1, char spec=' ');

	void print_retrack(int width_, int level=1);

	void print_compare(int bv,int cv,string txt);


	void print_input(int level=2);

	void endl_();
	void cls();
};
void UmaSCE_UI::UIcolor(int color)//1:Red,2:Yellow,3:Green,4:White,5:紫色,6:青色,Another:Default.

{
	switch (color)
	{
	case 1:cout << "\033[1m\033[31m"; break;
	case 2:cout << "\033[1m\033[33m"; break;
	case 3:cout << "\033[1m\033[32m"; break;
	case 4:cout << "\033[1m\033[37m"; break;
	case 5:cout << "\033[1m\033[35m"; break;
	case 6:cout << "\033[1m\033[36m"; break;
	default:cout << "\033[39m"; break;
	}
}

void UmaSCE_UI::UIspecific(char spec)
{
	if (spec == '_')
		cout << "\033[1m\033[4m";
	else if (spec == '-')
		cout << "\033[1m\033[9m";
}

void UmaSCE_UI::UIreset()
{
	cout << "\033[0m";
}

void UmaSCE_UI::print_title(string title, int color, bool enter, char spec)
{
	UIcolor(color);
	UIspecific(spec);
	UIspecific('_');
	cout << setw(40) << setfill(' ');
	cout << "\b\b\b\b\b\b\b\b\b\b" << "\b\b\b\b\b\b\b\b\b\b" << "\b\b\b\b\b\b\b\b\b\b" << "\b\b\b\b\b\b\b\b\b\b";
	cout << "-> " << title ;
	UIreset();
	if (enter)
	{
		cout << endl;

	}
}


void UmaSCE_UI::print_text(string text, int color, bool enter, char spec)
{
	UIcolor(color);
	UIspecific(spec);
	cout << text;
	UIreset();
	if (enter)
	{
		cout << endl;
	}
}

void UmaSCE_UI::print_text(char text, int color, bool enter, char spec)
{
	UIcolor(color);
	UIspecific(spec);
	cout<<text;
	UIreset();
	if (enter)
	{
		cout << endl;
	}
}

void UmaSCE_UI::print_option(string option, string key, bool is_status, int status_level, int color, bool enter, char spec)
{
	UIcolor(color);
	UIspecific(spec);
	cout << "  [" << key << "] " << option;
	if (is_status)
	{
		print_status(status_level);
	}
	UIreset();
	if (enter)
	{
		cout << endl;
	}
}

void UmaSCE_UI::print_tip(string tip, int color, bool enter, char spec)
{
	UIcolor(color);
	UIspecific(spec);
	switch (color)
	{
	case 1:cout << "× " << tip << " ×"; break;
	case 2:cout << "! " << tip << " !"; break;
	default:cout << "- " << tip << " -"; break;
	}
	UIreset();
	if (enter)
	{
		cout << endl;
	}

}

void UmaSCE_UI::print_retrack(int width_, int level)
{
	string blank;
	for (int i = 0; i < width_; i++)
	{
		blank[i] = ' ';
	}
	for (int i = 1; i <= level; i++)
	{
		cout << blank;
	}
	UIreset();
}

void UmaSCE_UI::print_input(int level)
{
	UIcolor(level);
	cout << "# ";
	UIreset();
}

void UmaSCE_UI::print_status(int level)
{
	UIcolor(level);
	cout << " ·";
}

void UmaSCE_UI::endl_()
{
	cout << endl;
}

void UmaSCE_UI::cls()
{
    #ifdef _WIN32
	system("cls");
	#endif
	#ifdef __unix__
	system("clear");
	#endif
}

void UmaSCE_UI::print_compare(int bv, int cv, string txt)
{
	if(bv==0)
	{
		for(int i=0;i<10;i++)
		{
			cout<<"\033[2m\033[46m ";
			return;
		}
	}
	else if(cv==0)
	{
		for(int i=0;i<10;i++)
		{
			cout<<"\033[2m\033[41m ";
			return;
		}
	}
	int sum=cv+bv;
	double bvr=bv/static_cast<double>(sum);
	double cvr=1-bvr;

	int bvi=bvr*10;
	int cvi=cvr*10;
	if(10 != bvi+cvi)
	{
		if(bvi>cvi)
		{
			++bvi;
		}
		else
		{
			++cvi;
		}
	}
	cout<<"sum:"<<bvi+cvi;
	cout<<" "<<txt<<" ";
	cout<<"\033[2m\033[46m";
	for(int i=0;i<bvi;i++)
	{
		cout<<"  ";
	}
	cout<<"\033[2m\033[41m";
	for(int i=0;i<cvi;i++)
	{
		cout<<"  ";
	}
	cout<<"\033[0m";
	cout<<" "<<txt<<" ";
}

}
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
    umaSCE_main::umaSCE_tools::model::old_ui::UmaSCE_UI oui;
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
          oui.print_text(" ",1,0);
          x_show++;
        }
        oui.print_text(to_string(line),6,0);
        oui.print_text("| ",5,0);
        //char temp_char_a;



        oui.print_text(line_in,4,1);
        //ui.print_retrack(4);
        oui.print_text("    ",4,0);
        oui.print_text("| ",5,0);
        x_show=1;
        int e_line_length=(column)-column_important;
        while(x_show<column_important){
          oui.print_text(" ",1,0);
          x_show++;
        };
        x_show=0;
        while(x_show<e_line_length){
          oui.print_text("^",3,0);
          x_show++;
        };
        oui.print_text(" ",1,1);
        x_show=1;
        //ui.print_retrack(4);
        oui.print_text("    ",4,0);
        oui.print_text("| ",5,0);
        while(x_show<column_important){
          oui.print_text(" ",1,0);
          x_show++;
        };
        oui.print_text("(here)",2,1);
        ui.insertText("<等待其他工作完成>",umaColor::DEFAULT);
        ui.run();
    }
  

};

};
//设置读写
namespace umaSCE_main::umaSCE_tools::Settings{};

