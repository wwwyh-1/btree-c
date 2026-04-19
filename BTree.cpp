#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <memory.h>

#include "BTree.h"

//1.初始化
void Init_BTree(BTree* pTree)
{
    //assert
    pTree->root = NULL;
}

//2.打印(中序遍历 可以用递归)
void Show_InOrder(BNode* root)
{
    if (NULL == root)
        return;

    for (int i = 0; i < root->key_num; i++)
    {
        Show_InOrder(root->ptr_arr[i]);
        printf("%d ", root->key_arr[i + 1]);
    }
    Show_InOrder(root->ptr_arr[root->key_num]);
}

//3.搜索
Result* Search_BT(BNode* root, ElemType key)
{
    Result* res = (Result*)malloc(sizeof(Result));
    if (res == NULL)
        exit(EXIT_FAILURE);
    BNode* p = root;
    BNode* pp = NULL;

    int i = 0;
    while (p != NULL)
    {
        i = 1;
        while (i <= p->key_num)
        {
            if (p->key_arr[i] < key)
            {
                i++;
            }
            else if (p->key_arr[i] > key)
            {
                pp = p;
                p = p->ptr_arr[i - 1];
            }
            else
            {
                res->tag = true;
                res->pNode = p;
                res->index = i;
                return res;
            }
        }
        pp = p;
        p = p->ptr_arr[p->key_num];
    }

    res->tag = false;
    res->pNode = pp;
    res->index = i;

    return res;
}
//4.插入函数
bool Insert_BT(BTree* pTree, ElemType key)
{
    //1.通过搜索函数去查找key值是否存在，用指针Result*  res来接收其返回值
    Result* res = Search_BT(pTree->root, key);

    //2.如果key值存在，则直接退出
    if (res->tag)
        return true;

    BNode* p = res->pNode;
    //3.如果key值不存在，则根据搜索函数的返回值result结构体里面的信息来对key进行插入
    for (int i = p->key_num; i >= res->index; i--)
        p->key_arr[i + 1] = p->key_arr[i];
    p->key_arr[res->index] = key;

    //4.更新一下插入节点的有效元素元素个数(+1)
    p->key_num++;

    //5.对插入节点的有效元素元素个数做判断，看是否上溢出，如果没有上溢出，无需调整直接结束
    if (p->key_num < M)
        return true;

    //6.如果上溢出了，则直接调用插入函数的调整函数(分裂)
    Insert_Adjust_SplitNode(pTree, p);

    return true;
}

//5.节点的分裂(插入函数的调整函数)
//返回值可能性1：如果这个函数只单独进行一次分裂，则需要将其父节点扔出来，让我们在外面去判断是否出现连续的上溢出
//返回值可能性2：如果这个函数接收参数是第一次分裂的节点Node，但是其后续所以的调整全部由这个函数来完成，则返回值可以不要(有没有连续上溢出，外面是不管的，全部靠这个函数单独完成)
//我们这里选第二种：也就是说插入key之后，如果有节点溢出，则将这个节点传递进来就完事了
void Insert_Adjust_SplitNode(BTree* pTree, BNode* node)
{




}



int main()
{

    return 0;
}