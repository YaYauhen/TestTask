#ifndef LISTNODE_H
#define LISTNODE_H

#include <iostream>
#include <string>


struct ListNode
{
    ListNode *prev = nullptr;
    ListNode *next = nullptr;
    ListNode *rand = nullptr;
    std::string data;
};

ListNode* readListNode(std::string &fname);
bool serializeListNode(ListNode *head, std::string &fname);
ListNode* deserializeListNode(std::string &fname);
void printListNode(ListNode *head);
void deleteListNode(ListNode *head);

#endif // LISTNODE_H
