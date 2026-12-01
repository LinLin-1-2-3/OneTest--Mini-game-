#define _CRT_SECURE_NO_WARNINGS
#include"推箱子小游戏地图.h"
//char key = _getch();   // 按下键盘立刻响应，不需要按回车
//printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");//清屏
//system("cls");//清屏



//推箱子（Sokoban）
//玩法：WASD 推箱子到目标点，箱子不能拉只能推，推错了可以按 R 重开。
//有意思在哪：关卡设计本身就是解谜，写地图、写碰撞检测、写“推箱子”的规则，逻辑很过瘾。
//用到：二维数组、键盘输入、状态判断。比贪吃蛇更练逻辑。


//墙#	玩家&	箱子@	空位*	终点+

char level_temp[20][31];//临时地图

//图1：大小10*30
char level_data_1[10][31]=
{
	"##############################",
	"###********&##################",
	"######@*######################",
	"######**######################",
	"######**######################",
	"######**######################",
	"#####*******************+#####",
	"#####***######################",
	"##############################",
	"##############################"
};
int level_1_length = 30, level_1_height = 10;//地图尺寸
int p1_locat[2] = { 2 - 1,12 - 1 };//主角位置（考虑数组使用，坐标都减一）



void menu_1();//一级菜单&主菜单
void printmap(int length, int height);//打印&刷新地图界面
char action();//键盘录入和改变主角位置
void menu_2();


int main()
{
	menu_1();
	int choice = -1;
	scanf("%d", &choice);
	while (getchar() != '\n');//清除本行无关数据
	if (choice != 1)return 0;//只有输入1时进入游戏


	choice = -1;
	menu_2();
	scanf("%d", &choice);


	for (int i = 0; i < level_1_height; i++)strcpy(level_temp[i], level_data_1[i]);//将地图数据 复制到 临时地图

	while (1)
	{
		printmap(level_1_length, level_1_height);//刷新地图
		char setting = action();
		if (setting == 'q')return 0;//退出
		if (setting == 'r')//重新开始
		{
			for (int i = 0; i < level_1_height; i++)strcpy(level_temp[i], level_data_1[i]);//地图重置
			p1_locat[0] = 2 - 1;
			p1_locat[1] = 12 - 1;
		}
		if (setting == 'w')//赢了
		{
			printmap(level_1_length, level_1_height);//刷新地图
			printf("你赢了！游戏结束\n");
			return 0;
		}
	}
	return 0;
}




void menu_1() 
{
	system("cls");//清屏
	printf("xxxXXX--- 推 箱 子 ---XXXxxx\n\n");
	printf("1.开始游戏\n2.退出游戏\n");
}

void menu_2()
{
	system("cls");//清屏
	printf("xxxXXX--- 推 箱 子 ---XXXxxx\n\n");
	printf("1.（输入关卡数字1～20）\t\t2.返回\n");
	/*for (int i = 1, level = 1; i <= 10; i++)
	{
		for (int j = 1; j <= 10; j++)
		{
			printf("关卡%d\t", level);
			level++;
		}
		printf("\n");
	}*/
}

void printmap(int length, int height)
{
	system("cls");//清屏
	printf("  xxxXXX--- 推 箱 子 ---XXXxxx\n\n");
	printf("   q退出\t\tr重新开始\n");
	printf(" 墙#	玩家&	箱子@	空位*	终点+\n\n\n");
	for (int i = 0; i < height;i++)
	{
		for (int j=0;j< length;j++)
		{
			printf("%c", level_temp[i][j]);
		}
		printf("\n");
	}
}

char action()
{
	char key = _getch();
	if (key == 'q')return 'q';
	if (key == 'r')return 'r';

	int dy = 0, dx = 0;//dy：垂直偏移量，dx：水平偏移量
	if (key == 'w')dy--;//上
	if (key == 's')dy++;//下
	if (key == 'a')dx--;//左
	if (key == 'd')dx++;//右

	//判断有没有碰到墙和地图外
	if (p1_locat[0] + dy >= 0 && p1_locat[0] + dy < level_1_height &&//垂直
		p1_locat[1] + dx >= 0 && p1_locat[1] + dx < level_1_length &&//水平
		level_temp[p1_locat[0] + dy][p1_locat[1] + dx] != '#')//不是墙
	{

		//1.不推箱移动
		if (level_temp[p1_locat[0] + dy][p1_locat[1] + dx] == '*')//判定能不能不推箱移动
		{
			char temp = 0;

			//移动主角
			temp = level_temp[p1_locat[0]][p1_locat[1]];
			level_temp[p1_locat[0]][p1_locat[1]] = level_temp[p1_locat[0] + dy][p1_locat[1] + dx];
			level_temp[p1_locat[0] + dy][p1_locat[1] + dx] = temp;

			p1_locat[0] += dy;
			p1_locat[1] += dx;
			return 0;
		}

		//2.推箱移动
		if (level_temp[p1_locat[0] + dy][p1_locat[1] + dx] == '@' &&//确定玩家能碰到箱
			level_temp[p1_locat[0] + 2 * dy][p1_locat[1] + 2 * dx] == '*')//箱能不能移动
		{

			char temp2 = 0;

			//移动箱子
			temp2 = level_temp[p1_locat[0] + 2 * dy][p1_locat[1] + 2 * dx];
			level_temp[p1_locat[0] + 2 * dy][p1_locat[1] + 2 * dx] = level_temp[p1_locat[0] + dy][p1_locat[1] + dx];
			level_temp[p1_locat[0] + dy][p1_locat[1] + dx] = temp2;

			//移动玩家
			temp2 = level_temp[p1_locat[0]][p1_locat[1]];
			level_temp[p1_locat[0]][p1_locat[1]] = level_temp[p1_locat[0] + dy][p1_locat[1] + dx];
			level_temp[p1_locat[0] + dy][p1_locat[1] + dx] = temp2;

			p1_locat[0] += dy;
			p1_locat[1] += dx;
			return 0;
		}

		//3.到达终点
		if (level_temp[p1_locat[0] + dy][p1_locat[1] + dx] == '@' &&//确定玩家能碰到箱
			level_temp[p1_locat[0] + 2 * dy][p1_locat[1] + 2 * dx] == '+')//箱能不能到终点
		{
			//移动
			level_temp[p1_locat[0] + 2 * dy][p1_locat[1] + 2 * dx] = level_temp[p1_locat[0] + dy][p1_locat[1] + dx];
			level_temp[p1_locat[0] + dy][p1_locat[1] + dx] = level_temp[p1_locat[0]][p1_locat[1]];
			level_temp[p1_locat[0]][p1_locat[1]] = '*';

			p1_locat[0] += dy;
			p1_locat[1] += dx;
			return 'w';// win 赢
		}
	}
	return 0;
}

