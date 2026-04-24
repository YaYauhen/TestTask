#include <fstream>
#include <vector>
#include <map>
#include <cstdint>
#include <stdlib.h>
#include "listNode.h"

const std::string INNAME = "inlet.in",
                  OUTNAME = "outlet.out";       // you can set other file names here

const uint32_t DATA_SIZE = 1000, LIST_SIZE = 1e6;    // you can set other sizes here


ListNode* readListNode(std::string &fname)
{
    if (fname == "")
        fname = INNAME;

    ListNode *head = nullptr;
    try
    {
        head = new ListNode;
    }
    catch (const std::exception &ex)
    {
        return nullptr;
    }

    std::ifstream in(fname);
    ListNode *cur = head, *next = nullptr;
    std::map<uint32_t, ListNode*> indNode;
    std::vector<int> indexes;
    uint32_t count = 0;

    if (in.is_open())
    {
        char buf[DATA_SIZE + 1];
        while (in.get(buf, DATA_SIZE + 1, ';'))
        {
            if (count > 0)
            {
                try
                {
                    next = new ListNode;
                }
                catch (const std::exception &ex)
                {
                    next = nullptr;
                }
                cur->next = next;
                if (!next)
                    break;
                next->prev = cur;
                cur = next;
            }

            in.get();
            char ind[4];
            in.get(ind, 4);
            in.get();
            int randInd = atoi(ind);
            indexes.push_back(randInd);

            cur->data = std::string(buf);
            indNode[count++] = cur;
            if (count == LIST_SIZE)
                break;
        }

        in.close();

        cur = head;
        for (int32_t curInd : indexes)
        {
            if ((curInd >= 0) && (curInd < count))
                cur->rand = indNode.at(curInd);;
            cur = cur->next;
            if (cur == nullptr)
                break;
        }
    }

    return head;
}

bool serializeListNode(ListNode *head, std::string &fname)
{
    if (!head)
        return false;

    if (fname == "")
        fname = OUTNAME;
    std::ofstream out(fname, std::ofstream::binary);
    if (!out.is_open())
        return false;

    ListNode *cur = head;
    std::map<ListNode*, int32_t> randInds;
    int32_t count = 0;
    while (cur)
    {
        randInds[cur] = count++;
        cur = cur->next;
    }
    cur = head;
    while (cur)
    {
        out.write(cur->data.data(), cur->data.size());
        out.put(';');

        int32_t ind;
        try
        {
            ind = randInds.at(cur->rand);
        }
        catch (const std::exception &ex)
        {
            ind = -1;
        }
        out.write(reinterpret_cast<const char*>(&ind), sizeof(ind));

        cur = cur->next;
    }

    return true;
}

ListNode* deserializeListNode(std::string &fname)
{
    if (fname == "")
        fname = OUTNAME;
    std::ifstream in(fname, std::ifstream::binary);
    if (!in.is_open())
        return nullptr;

    ListNode *head = nullptr;
    try
    {
        head = new ListNode;
    }
    catch (const std::exception &ex)
    {
        return nullptr;
    }

    const uint32_t SZ = sizeof(uint32_t);
    char buf[DATA_SIZE + 1];
    ListNode *cur = head, *next = nullptr;
    uint32_t count = 0;
    std::vector<int32_t> randInds;
    std::map<uint32_t, ListNode*> indNodes;

    while (in)
    {
        in.get(buf, DATA_SIZE + 1, ';');
        if (in.eof())
            break;
        std::string str = std::string(buf);
        in.get();
        in.read(buf, SZ);
        int32_t ind;
        memcpy(&ind, buf, SZ);
        randInds.push_back(ind);

        if (count > 0)
        {
            try
            {
                next = new ListNode;
            }
            catch (const std::exception &ex)
            {
                next = nullptr;
            }
            cur->next = next;
            if (!next)
                break;
            next->prev = cur;
            cur = next;
        }

        cur->data = str;
        indNodes[count++] = cur;
    }

    in.close();

    cur = head;
    for (int32_t curInd : randInds)
    {
        if ((curInd >= 0) && (curInd < count))
            cur->rand = indNodes.at(curInd);;
        cur = cur->next;
        if (cur == nullptr)
            break;
    }

    return head;
}

void printListNode(ListNode *head)
{
    ListNode *cur = head;
    while (cur)
    {
        std::cout << cur->data << " -> ";
        if (cur->rand)
            std::cout << cur->rand->data;
        else
            std::cout << "nullptr";
        std::cout << std::endl;
        cur = cur->next;
    }
}

void deleteListNode(ListNode *head)
{
    while (head)
    {
        ListNode *next = head->next;
        delete head;
        head = next;
    }
}

