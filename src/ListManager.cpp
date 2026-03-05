#include "ListManager.h"
#include "ListNode.h"
#include <unordered_map>
#include <fstream>
#include <iostream>

void ListManager::updateCheckSum( uint64_t& checkSum, const void* data, size_t size ){
    const uint8_t* bytes = static_cast<const uint8_t*>(data);
    for(size_t i = 0; i < size; i++){
        checkSum = (checkSum * 31) + bytes[i];
    }
}

int ListManager::getNodeIndex( ListNode* target, const std::unordered_map<ListNode*, int>& nodeMap )
{
    if ( target == nullptr ) {
        return -1;
    }
    
    auto it = nodeMap.find( target );
    if ( it != nodeMap.end() ) {
        return it->second;
    }
    
    return -1;
}

ListNode* ListManager::readFromText( const std::string& filename )
{
    std::ifstream file( filename );
    if( !file.is_open() ) 
        return nullptr;
        
    std::vector<ListNode*> nodes;
    std::vector<int> randInds;
    std::string line;
        
    // read from the file
    while( std::getline(file, line) )
    {
        if( line.empty() ) continue;
            
        // search for the last char ';'
        size_t lastSemicolon = line.find_last_of( ';' );
        if( lastSemicolon == std::string::npos ) continue;
        try {
            std::string data = line.substr( 0, lastSemicolon );
            int randInx = std::stoi(line.substr( lastSemicolon + 1) );

            ListNode* newNode = new ListNode();
            newNode->data = data;
            nodes.push_back( newNode );
            randInds.push_back( randInx );
        } catch (...) { continue; }
    }

    // creating a link to the nodes (O(n))
    for(size_t i = 0; i < nodes.size(); i++)
    {
        if( i < nodes.size() - 1 )
            nodes[i]->next = nodes[i + 1];
        if( i > 0 ) 
            nodes[i]->prev = nodes[i - 1];
            
        int rInx = randInds[i];
        if( rInx != -1 && rInx < static_cast<int>(nodes.size()) )
        {
            nodes[i]->rand = nodes[rInx];
        } else {
            nodes[i]->rand = nullptr;
        }
    }

    return nodes.empty() ? nullptr : nodes[0];
}

void ListManager::serialize( ListNode* head, const std::string& filename )
{
    std::ofstream out( filename, std::ios::binary );
    if ( !out.is_open() ) return;   
    
    uint64_t checkSum = 0;

    //use a hash map for O(1) pointer-to-index lookup
    std::unordered_map<ListNode*, int> nodeToIndex;
    nodeToIndex.reserve( 1000000 );
    nodeToIndex[nullptr] = -1;

    std::vector<ListNode*> nodes;
    ListNode* curr = head;
    int index = 0;
    while( curr )
    {
        nodeToIndex[curr] = index++;
        nodes.push_back(curr);
        curr = curr->next;
    }

    size_t count = nodes.size();
    out.write( reinterpret_cast<const char*>(&count), sizeof(count) );
    updateCheckSum( checkSum, &count, sizeof(count) );

    for(ListNode* node : nodes)
    {
        // write string length followed by the raw string data
        size_t strLen = node->data.size();
        out.write( reinterpret_cast<const char*>(&strLen), sizeof(strLen) );
        updateCheckSum( checkSum, &strLen, sizeof(strLen) );
        
        out.write( node->data.c_str(), strLen );
        updateCheckSum( checkSum, node->data.c_str(), strLen );
        // resolve and write the random pointer index
        
        int randIdx = getNodeIndex( node->rand, nodeToIndex );
        out.write( reinterpret_cast<const char*>(&randIdx), sizeof(randIdx) );
        updateCheckSum( checkSum, &randIdx, sizeof(randIdx) );
    }
    out.write(reinterpret_cast<const char*>(&checkSum), sizeof(checkSum));
}

ListNode* ListManager::deserialize( const std::string& filename )
{
    std::ifstream in( filename, std::ios::binary );
    if( !in.is_open() ) return nullptr;
    
    uint64_t calculatedCheckSum = 0;
    size_t count = 0;
    in.read( reinterpret_cast<char*>(&count), sizeof(count) );
    updateCheckSum( calculatedCheckSum, &count, sizeof(count) );

    if( count == 0 ) return nullptr;
    std::vector<ListNode*> nodes( count );
    std::vector<int> randInds( count );

    // instantiate nodes and read data
    for( size_t i = 0; i < count; i++ )
    {
        nodes[i] = new ListNode();
        size_t strLen = 0;
        in.read( reinterpret_cast<char*>(&strLen), sizeof(strLen) );
        updateCheckSum(calculatedCheckSum, &strLen, sizeof(strLen));
        if (strLen > 0) {
            nodes[i]->data.resize( strLen );
            in.read( &nodes[i]->data[0], strLen );
            updateCheckSum( calculatedCheckSum, &nodes[i]->data[0], strLen );
        }
        in.read( reinterpret_cast<char*>(&randInds[i]), sizeof(int) );
        updateCheckSum(calculatedCheckSum, &randInds[i], sizeof(int));
    }

    uint64_t storedCheckSum = 0;
    in.read(reinterpret_cast<char*>(&storedCheckSum), sizeof(storedCheckSum));
    
    //If control sum don't match, file is corrupted
    if (calculatedCheckSum != storedCheckSum) {
        std::cerr << "CRITICAL ERROR: Checksum mismatch! File is corrupted." << std::endl;
        for (auto node : nodes) delete node; // Очищаем то, что успели создать
        return nullptr;
    }

    // reconstruct the list topology
    for( size_t i = 0; i < count; i++ ){
        if( i < count - 1 ) 
            nodes[i]->next = nodes[i + 1];
        if( i > 0 ) 
            nodes[i]->prev = nodes[i - 1];
        int rInx = randInds[i];
        if( rInx != -1 && rInx < static_cast<int>(count) ){
            nodes[i]->rand = nodes[rInx];
        } else{
            nodes[i]->rand = nullptr;
        }
    }
    return nodes[0];
}

void ListManager::clear( ListNode* head )
{
    ListNode* curr = head;
    while( curr )
    {
        ListNode* next = curr->next;
        delete curr;
        curr = next;
    }
}