#include "listNode.h"


int main()
{
    std::string in, out;
    ListNode *head = readListNode(in);

    if (head)
    {
        std::cout << "List read from file \"" << in << "\":\n";
        printListNode(head);
        if (!serializeListNode(head, out))
            std::cout << "Data srealization error\n";
        else
        {
            std::cout << std::endl << "List serialized to file \"" << out << "\":\n";
        }
    }
    else
        std::cout << "Data read error\n";

    deleteListNode(head);
    in.clear();
    out.clear();

    head = deserializeListNode(out);
    if (head == nullptr)
        std::cout << "Data desrealization error\n";
    else
    {
        std::cout << std::endl << "List deserialized from file \"" << out << "\":\n";
        printListNode(head);
    }

    deleteListNode(head);

    return 0;
}
