/*
 *  File name  : 推箱子小游戏.c
 *  Author     : LinLin (tomcat696@163.com)
 *  Date       : 2026-12-01
 *  Description: 把箱子都推到终点
 *  License    : 仅供学习交流使用，未经允许不得用于商业用途
 */


#include<stdio.h>
#include<string.h>
#include <conio.h>
#include<stdlib.h>



//墙#	空地_	终点.	玩家&	箱子@	箱子在终点$		玩家在终点+



typedef struct level_composition
{
	char map_data[30][40];
	int length;
	int height;
	int location[2];//主角位置
}M;


M level_data[20] = { 0 };


void road()
{

	int i = 0;
	//图1
	char level_data_1[10][31] =
	{
		"##############################",
		"###________&##################",
		"######@_######################",
		"######__######################",
		"######__######################",
		"######__######################",
		"#####___________________.#####",
		"#####___######################",
		"##############################",
		"##############################"
	};
	level_data[i].height = 10, level_data[i].length = 30;//地图尺寸
	level_data[i].location[0] = 2 - 1, level_data[i].location[1] = 12 - 1;//主角位置（考虑数组使用，坐标都减一）
	for (int j = 0; j < level_data[0].height; j++)strcpy(level_data[i].map_data[j], level_data_1[j]);//复制地图
	


	i++;
	//图2
	char level_data_2[6][10] =
	{
		"  ####   ",
		"###__####",
		"#_____@_#",
		"#_#__#@_#",
		"#_._.#&_#",
		"#########",
	};
	level_data[i].height = 6, level_data[i].length = 9;//地图尺寸
	level_data[i].location[0] = 5 - 1, level_data[i].location[1] = 7 - 1;//主角位置（考虑数组使用，坐标都减一）
	for (int j = 0; j < level_data[i].height; j++)strcpy(level_data[i].map_data[j], level_data_2[j]);//复制地图



	i++;
	//图3
	char level_data_3[7][9] =
	{
		" #######",
		" #_____#",
		" #_.@._#",
		"##_@&@_#",
		"#__.@._#",
		"#______#",
		"########",
	};
	level_data[i].height = 7, level_data[i].length = 8;
	level_data[i].location[0] = 4 - 1, level_data[i].location[1] = 5 - 1;
	for (int j = 0; j < level_data[i].height; j++)strcpy(level_data[i].map_data[j], level_data_3[j]);


	i++;
	//图4
	char level_data_4[8][8] =
	{
		"#######",
		"#_____#",
		"#_.@._#",
		"#_@.@_#",
		"#_.@._#",
		"#_@.@_#",
		"#__&__#",
		"#######",
	};
	level_data[i].height = 8, level_data[i].length = 7;
	level_data[i].location[0] = 7 - 1, level_data[i].location[1] = 4 - 1;
	for (int j = 0; j < level_data[i].height; j++)strcpy(level_data[i].map_data[j], level_data_4[j]);



	i++;
	//图5
	char level_data_5[7][7] =
	{
		"##### ",
		"#.__##",
		"#&@@_#",
		"##___#",
		" ##__#",
		"  ##.#",
		"   ###",
	};
	level_data[i].height = 7, level_data[i].length = 6;
	level_data[i].location[0] = 3 - 1, level_data[i].location[1] = 2 - 1;
	for (int j = 0; j < level_data[i].height; j++)strcpy(level_data[i].map_data[j], level_data_5[j]);


	i++;
	//图6
	char level_data_6[8][12] =
	{
		"      #####",
		"      #.__#",
		"      #.#_#",
		"#######.#_#",
		"#_&_@_@_@_#",
		"#_#_#_#_###",
		"#_______#  ",
		"#########  ",
	};
	level_data[i].height = 8,level_data[i].length = 11;
	level_data[i].location[0] = 5 - 1, level_data[i].location[1] = 3 - 1;
	for (int j = 0; j < level_data[i].height; j++)strcpy(level_data[i].map_data[j], level_data_6[j]);



	i++;
	//图7
	char level_data_7[8][10] =
	{
		"  ###### ",
		"  #____# ",
		"  #_##&##",
		"###_#_@_#",
		"#_..#_@_#",
		"#_______#",
		"#__######",
		"####     ",
	};
	level_data[i].height = 8, level_data[i].length = 9;
	level_data[i].location[0] = 3 - 1, level_data[i].location[1] = 7 - 1;
	for (int j = 0; j < level_data[i].height; j++)strcpy(level_data[i].map_data[j], level_data_7[j]);



	i++;
	//图8
	char level_data_8[9][8] =
	{
		"####   ",
		"#._##  ",
		"#.&_#  ",
		"#._@#  ",
		"##@_###",
		" #_@__#",
		" #____#",
		" #__###",
		" ####",
	};
	level_data[i].height = 9, level_data[i].length = 7;
	level_data[i].location[0] = 3 - 1, level_data[i].location[1] = 3 - 1;
	for (int j = 0; j < level_data[i].height; j++)strcpy(level_data[i].map_data[j], level_data_8[j]);



	i++;
	//图9
	char level_data_9[7][10] =
	{
		"     ### ",
		"######&##",
		"#____.$_#",
		"#___#___#",
		"#####@#_#",
		"    #___#",
		"    #####",
	};
	level_data[i].height = 7, level_data[i].length = 9;
	level_data[i].location[0] = 2 - 1, level_data[i].location[1] = 7 - 1;
	for (int j = 0; j < level_data[i].height; j++)strcpy(level_data[i].map_data[j], level_data_9[j]);


	
	i++;
	//图10
	char level_data_10[7][7] =
	{
		"##### ",
		"#_&_# ",
		"#...# ",
		"#@@@##",
		"#____#",
		"#____#",
		"######",
	};
	level_data[i].height = 7, level_data[i].length = 6;
	level_data[i].location[0] = 2 - 1, level_data[i].location[1] = 3 - 1;
	for (int j = 0; j < level_data[i].height; j++)strcpy(level_data[i].map_data[j], level_data_10[j]);



	i++;
	//图11
	char level_data_11[8][9] =
	{
		"########",
		"#___.._#",
		"#__&@@_#",
		"#####_##",
		"   #__#",
		"   #__#",
		"   #__#",
		"   ####",
	};
	level_data[i].height = 8, level_data[i].length = 8;
	level_data[i].location[0] = 2 - 1, level_data[i].location[1] = 4 - 1;
	for (int j = 0; j < level_data[i].height; j++)strcpy(level_data[i].map_data[j], level_data_11[j]);



	i++;
	//图12
	char level_data_12[8][10] =
	{
		"#######  ",
		"#_____###",
		"#__&@@..#",
		"####_##_#",
		"  #_____#",
		"  #__####",
		"  #__#   ",
		"  ####   ",
	};
	level_data[i].height = 8, level_data[i].length = 9;
	level_data[i].location[0] = 3 - 1, level_data[i].location[1] = 4 - 1;
	for (int j = 0; j < level_data[i].height; j++)strcpy(level_data[i].map_data[j], level_data_12[j]);



	i++;
	//图13
	char level_data_13[7][8] =
	{
		"#######",
		"#__$__#",
		"#_____#",
		"##_#_##",
		" #@&.# ",
		" #___# ",
		" ##### ",
	};
	level_data[i].height = 7, level_data[i].length = 8;
	level_data[i].location[0] = 5 - 1, level_data[i].location[1] = 4 - 1;
	for (int j = 0; j < level_data[i].height; j++)strcpy(level_data[i].map_data[j], level_data_13[j]);



	i++;
	//图14
	char level_data_14[7][8] =
	{
		" ####  ",
		" #__###",
		" #_@@_#",
		"##..._#",
		"#__&@_#",
		"#___###",
		"#####  ",
	};
	level_data[i].height = 7, level_data[i].length = 7;
	level_data[i].location[0] = 2 - 1, level_data[i].location[1] = 7 - 1;
	for (int j = 0; j < level_data[i].height; j++)strcpy(level_data[i].map_data[j], level_data_14[j]);



	i++;
	//图15
	char level_data_15[7][8] =
	{
		"###### ",
		"#___.# ",
		"#_##_##",
		"#__@@&#",
		"#_#___#",
		"#.__###",
		"#####  ",
	};
	level_data[i].height = 7, level_data[i].length = 7;
	level_data[i].location[0] = 4 - 1, level_data[i].location[1] = 6 - 1;
	for (int j = 0; j < level_data[i].height; j++)strcpy(level_data[i].map_data[j], level_data_15[j]);


	//墙#	空地_	终点.	玩家&	箱子@	箱子在终点$		玩家在终点+
	
	i++;
	//图16
	char level_data_16[7][8] =
	{
		" ####  ",
		" #__###",
		" #_@@_#",
		"##..._#",
		"#__&@_#",
		"#___###",
		"#####  ",
	};
	level_data[i].height = 7, level_data[i].length = 8;
	level_data[i].location[0] = 5 - 1, level_data[i].location[1] = 4 - 1;
	for (int j = 0; j < level_data[i].height; j++)strcpy(level_data[i].map_data[j], level_data_16[j]);


	
	i++;
	//图17
	char level_data_17[10][7] =
	{
		" #### ",
		"##__# ",
		"#._@# ",
		"#.@_# ",
		"#.@_# ",
		"#.@_# ",
		"#._@##",
		"#___&#",
		"##___#",
		" #####",
	};
	level_data[i].height = 10, level_data[i].length = 6;
	level_data[i].location[0] = 8 - 1, level_data[i].location[1] = 5 - 1;
	for (int j = 0; j < level_data[i].height; j++)strcpy(level_data[i].map_data[j], level_data_17[j]);



	i++;
	//图18
	char level_data_18[6][7] =
	{
		" ##### ",
		" #___# ",
		"##___##",
		"#_@@@_#",
		"#_.+._#",
		"#######",
	};
	level_data[i].height = 6, level_data[i].length = 7;
	level_data[i].location[0] = 5 - 1, level_data[i].location[1] = 4 - 1;
	for (int j = 0; j < level_data[i].height; j++)strcpy(level_data[i].map_data[j], level_data_18[j]);



	i++;
	//图19
	char level_data_19[13][23] =
	{
		"              ########",
		"              #__....#",
		"   ############__....#",
		"   #____#__@_@___....#",
		"   #_@@@#@__@_#__....#",
		"   #__@_____@_#__....#",
		"   #_@@_#@_@_@########",
		"####__@_#_____#",
		"#___#_#########",
		"#____@__##",
		"#_@@#@@_&#",
		"#___#___##",
		"#########",
	};
	level_data[i].height = 13, level_data[i].length = 22;
	level_data[i].location[0] = 11 - 1, level_data[i].location[1] = 9 - 1;
	for (int j = 0; j < level_data[i].height; j++)strcpy(level_data[i].map_data[j], level_data_19[j]);



	i++;
	//图20
	char level_data_20[18][18] =
	{
		"          #######",
		"          #__...#",
		"      #####__...#",
		"      #______...#",
		"      #__##__...#",
		"      ##_##__...#",
		"     ###_########",
		"     #_@@@_##    ",
		" #####__@_@_#####",
		"##___#@_@___#___#",
		"#&_@__@____@__@_#",
		"######_@@_@_#####",
		"     #_@____#    ",
		"     ####_###    ",
		"        #__#     ",
		"        #__#     ",
		"        #__#     ",
		"        ####     ",
	};
	level_data[i].height = 18, level_data[i].length = 17;
	level_data[i].location[0] = 11 - 1, level_data[i].location[1] = 2 - 1;
	for (int j = 0; j < level_data[i].height; j++)strcpy(level_data[i].map_data[j], level_data_20[j]);

	

};








