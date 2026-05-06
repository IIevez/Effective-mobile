#include <string>
#include <iostream>
#include <fstream>
#include <unordered_map>
#include <vector>


struct ListNode {
    // ListNode модифицировать нельзя
    ListNode* prev = nullptr; // указатель на предыдущий элемент или nullptr
    ListNode* next = nullptr;
    ListNode* rand = nullptr; // указатель на произвольный элемент данного списка, либо `nullptr` 
    std::string data; // произвольные пользовательские данные 
};

class Test_task {
public:
    ListNode* deserealize(const std::string filename);
    void serealize(ListNode* node, const std::string filename);
};

int main()
{
    Test_task dev;
    ListNode* answer = dev.deserealize("inlet.in");
    dev.serealize(answer, "outlet.out");
    return 0;
}

void Test_task::serealize(ListNode* node, const std::string filename) {
    std::ofstream output(filename, std::ios::binary);
    std::unordered_map<ListNode*, int> Map;
    ListNode* buffer = node;
    int index = 0;
    while (buffer != nullptr) {
        Map[buffer] = index++;
        buffer = buffer->next;
    }
    buffer = node;
    while (buffer != nullptr) {
        int oi = (buffer->rand == nullptr) ? Map[buffer->rand] : -1;
        //oi-outindex
        output << buffer->data << ";" << oi << std::endl;
        buffer = buffer->next;
    }
}

ListNode* Test_task::deserealize(const std::string filename) {
    std::ifstream input(filename,std::ios::binary);
    if (!input.is_open()) { return nullptr;}
    std::vector<ListNode*> nodes;
    std::vector<int> randIn;
    std::string line;
    while (std::getline(input,line,';')) {
        std::string indexStr;
        if (!std::getline(input, indexStr)) break;
        ListNode* newNode = new ListNode();
        newNode->data = line;
        if (!nodes.empty()) {
            newNode->prev = nodes.back();
            nodes.back()->next = newNode;
        }

        nodes.push_back(newNode);
        randIn.push_back(std::stoi(indexStr));
    }
    for (int i = 0; i < nodes.size(); i++) {
        int buf = randIn[i];
        if (buf > 0 && buf < nodes.size()) {
            nodes[i]->rand = nodes[buf];
        }
    }
    input.close();
}

