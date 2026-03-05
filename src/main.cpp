#include "ListManager.h"
#include <iostream>

int main()
{
    ListManager manager;
    ListNode* originalHead = manager.readFromText( "inlet.in" );

    if(originalHead)
    {
        std::cout << "List loaded" << std::endl;
        manager.serialize( originalHead, "outlet.out" );
        std::cout << "Serialization complete" << std::endl;

        ListNode* restoredHead = manager.deserialize( "outlet.out" );
        if(restoredHead && restoredHead->data == originalHead->data)
        {
            std::cout << "Success, data restored" << std::endl;   
        }
        manager.clear( originalHead );
        manager.clear( restoredHead );
    } else {
        std::cerr << "Failed to load list or file is empty" << std::endl;
    }
    return 0;
}