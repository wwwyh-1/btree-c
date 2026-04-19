#pragma once

#define M 5 //阶数 
typedef int ElemType;

//B-树有效节点的结构体设计
typedef struct BNode
{
	int key_num;//1.节点中有效元素个数
	ElemType key_arr[M + 1]; //2.一个数组，用来存储若干个有效值元素
	struct BNode* ptr_arr[M + 1];//3.一个数组，用来存储若干个孩子指针
	struct BNode* parent;//4.双亲指针
}BNode;

//B-树辅助节点的结构体设计
typedef struct BTree
{
	BNode* root;//1.一个指针，指向B-树的根节点
}BTree;

//查找函数返回值结构体设计
typedef struct Result
{
	bool tag;//1.找没找到
	BNode* pNode;//2.所在节点地址
	int index;//3.所在节点中的第几号下标上
}Result;
/*
假如tag为真，则说明要找的key值一定存在，且一定存在于pNode节点中的
第index下标上

假如tag为假，则说明要找的key值一定不存在，但是如果想插入这个值，插
入位置一定在pNode节点中的第index下标上
*/



//1.初始化
void Init_BTree(BTree* pTree);

//2.打印(中序遍历 可以用递归)
void Show_InOrder(BNode* root);

//3.搜索
Result* Search_BT(BNode* root, ElemType key);

//4.插入函数
bool Insert_BT(BTree* pTree, ElemType key);

//5.节点的分裂(插入函数的调整函数)
//返回值可能性1：如果这个函数只单独进行一次分裂，则需要将其父节点扔出来，让我们在外面去判断是否出现连续的上溢出
//返回值可能性2：如果这个函数接收参数是第一次分裂的节点Node，但是其后续所以的调整全部由这个函数来完成，则返回值可以不要(有没有连续上溢出，外面是不管的，全部靠这个函数单独完成)
//我们这里选第二种：也就是说插入key之后，如果有节点溢出，则将这个节点传递进来就完事了
void Insert_Adjust_SplitNode(BTree* pTree, BNode* node);
