/*
 *  File name  : 推箱子小游戏.c
 *  Author     : LinLin (tomcat696@163.com)
 *  Date       : 2026-12-01
 *  Description: 把箱子都推到终点
 *  License    : 仅供学习交流使用，未经允许不得用于商业用途
 */


#define _CRT_SECURE_NO_WARNINGS
#include"推箱子小游戏地图.h"
//char key = _getch();   // 按下键盘立刻响应，不需要按回车
//printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");//清屏
//system("cls");//清屏



//推箱子（Sokoban）
//玩法：WASD 推箱子到目标点，箱子不能拉只能推，推错了可以按 Q 重开。


//墙#	空地_	终点.	玩家&	箱子@	箱子在终点$		玩家在终点+


M map_temp;//选关临时数据
int choice_map = 0;//选关


void menu_1();//主菜单&一级菜单
void menu_2(char choice3);//选关&二级菜单
void load_map();//载入地图
void printmap();//打印&刷新地图界面
char action();//移动判定


int main()
{
	road();//载入代码里写的地图

	//一级菜单
	one:
	while (1)
	{
		menu_1();
		char choice = _getch();
		if (choice == '1')break;//只有输入1时进入游戏
		else if (choice == '2')return 0;
	}

	//二级菜单
	two:
	menu_2(' ');
	while (1)
	{
		char choice = _getch();
		if (choice == 'e')break;
		else if (choice == 't')goto one;
		menu_2(choice);
	}

	//加载地图
	load_map();

	//游戏ing
	while (1)
	{
		//刷新地图
		printmap();
		char setting = action();
		
		//退出
		if (setting == 'x')return 0;

		//重新开始
		if (setting == 'q')	load_map();

		//返回菜单
		if (setting == 't')goto two;

		//胜利判断
		int box_count = 0;
		for(int i=0;i< map_temp.height;i++)
			for (int j = 0; j < map_temp.length; j++)
			{
				if (map_temp.map_data[i][j] == '@')box_count++;
			}
		if (box_count==0)
		{
			printmap();//刷新地图
			printf("你赢了！\n");
			printf("\n按任意键继续...");
			char temp3 = _getch();
			goto two;
		}
	}
	return 0;
}




void menu_1() 
{
	system("cls");//清屏
	printf("xxxXXX--- 推 箱 子 ---XXXxxx\n\n");
	printf("1.开始游戏\n2.退出游戏\n");
	printf("玩法：WASD 推箱子到目标点，箱子不能拉只能推，推错了可以按 Q 重开。\n");
}

void menu_2(char choice3)
{
	system("cls");//清屏

	if (choice3 == 'a')choice_map--;
	else if (choice3 == 'd')choice_map++;
	if (choice_map > 19)choice_map = 0;
	else if (choice_map < 0)choice_map = 19;

	printf("xxxXXX--- 推 箱 子 ---XXXxxx\n\n");
	printf("按A / D选关，E确认\t\t按T返回上一菜单\n");
	printf("\n\n");
	printf("         ———————\n");
	printf("     ＜<  第%d关  >＞\n", choice_map + 1);
	printf("         ———————\n");
}

void load_map()
{
	map_temp.length = level_data[choice_map].length;
	map_temp.height = level_data[choice_map].height;
	map_temp.location[0] = level_data[choice_map].location[0];//复制主角位置 
	map_temp.location[1] = level_data[choice_map].location[1];
	for (int i = 0; i < map_temp.height; i++)strcpy(map_temp.map_data[i], level_data[choice_map].map_data[i]);//将地图数据 复制到 临时地图
}

void printmap()
{
	system("cls");//清屏
	printf("  xxxXXX--- 推 箱 子 ---XXXxxx\n\n");
	printf("   Q重新开始\t\tR撤回\t\tT返回菜单\t\tX退出\n");
	printf(" 墙#	空地_	终点.	玩家&	箱子@	箱子在终点$		玩家在终点+\n\n\n");
	for (int i = 0; i < map_temp.height;i++)
	{
		printf("%s", map_temp.map_data[i]);
		printf("\n");
	}
}

char action()
{
	char key = _getch();
	if (key == 'q')return 'q';
	if (key == 'r')return 'r';
	if (key == 't')return 't';
	if (key == 'x')return 'x';

	int dy = 0, dx = 0;//dy：垂直偏移量，dx：水平偏移量
	if (key == 'w')dy--;//上
	if (key == 's')dy++;//下
	if (key == 'a')dx--;//左
	if (key == 'd')dx++;//右

	//简化变量名，太长真的看的眼花。。。。。。
	int len= map_temp.length;
	int hei= map_temp.height;
	int loca[2] = { map_temp.location[0] ,map_temp.location[1] };//主角位置
	char map[30][40] = { 0 };
	for (int j = 0; j < map_temp.height; j++)strcpy(map[j], map_temp.map_data[j]);


	//判断有没有碰到墙和地图外
	if (loca[0] + dy >= 0 && loca[0] + dy < hei &&//垂直
		loca[1] + dx >= 0 && loca[1] + dx < len &&//水平
		map[loca[0] + dy][loca[1] + dx] != '#')//不是墙
	{

		//判断终点：空地
		if (map[loca[0] + dy][loca[1] + dx] == '_')
			map[loca[0] + dy][loca[1] + dx] = '&';

		//判断终点：终点
		else if (map[loca[0] + dy][loca[1] + dx] == '.')
			map[loca[0] + dy][loca[1] + dx] = '+';

		//判断终点：箱子&箱子在终点
		else if ((map[loca[0] + dy][loca[1] + dx] == '@' ||
			map[loca[0] + dy][loca[1] + dx] == '$') &&
			(map[loca[0] + 2 * dy][loca[1] + 2 * dx] == '_' ||
				map[loca[0] + 2 * dy][loca[1] + 2 * dx] == '.'))
		{
			//移动玩家
			if(map[loca[0] + dy][loca[1] + dx] == '@')map[loca[0] + dy][loca[1] + dx] = '&';
			else if (map[loca[0] + dy][loca[1] + dx] == '$')map[loca[0] + dy][loca[1] + dx] = '+';

			//移动箱子
			if (map[loca[0] + 2 * dy][loca[1] + 2 * dx] == '.')map[loca[0] + 2 * dy][loca[1] + 2 * dx] = '$';
			else if (map[loca[0] + 2 * dy][loca[1] + 2 * dx] == '_')map[loca[0] + 2 * dy][loca[1] + 2 * dx] = '@';
		}

		//判断是否移动成功
		if (map[loca[0] + dy][loca[1] + dx] == '&'|| map[loca[0] + dy][loca[1] + dx] == '+')
		{
			if (map[loca[0]][loca[1]] == '&')
				map[loca[0]][loca[1]] = '_';
			else if (map[loca[0]][loca[1]] == '+')
				map[loca[0]][loca[1]] = '.';
			loca[0] += dy;
			loca[1] += dx;

			//把变量名变长。。。。
			map_temp.location[0] = loca[0];
			map_temp.location[1] = loca[1];
			for (int j = 0; j < map_temp.height; j++)strcpy(map_temp.map_data[j], map[j]);

			return 0;
		}
	}
	return 0;
}

