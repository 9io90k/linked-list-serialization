#pragma once
#include <vector>
#include <string>
#include "ListNode.h"
#include <unordered_map>
#include <cstdint>
class ListManager {
public:
    // build list from file
    ListNode* readFromText( const std::string& filename );

    // serialization in binary file
    void serialize( ListNode* head, const std::string& filename );

    // deserization from binary file
    ListNode* deserialize( const std::string& filename );

    // clear memory struct ListNode
    void clear( ListNode* head );

private:
    // helper to safely resolve ptr to index O(1)
    int getNodeIndex( ListNode* target, const std::unordered_map<ListNode*, int>& nodeMap );

    void updateCheckSum( uint64_t& checkSum, const void* data, size_t size );
};
