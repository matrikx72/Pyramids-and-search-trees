#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>

struct PyramidNodeInfo 
{
    int level;
    std::string type;
    int parentValue;
    int value;
};

bool comparePyramidNodes(const PyramidNodeInfo& a, const PyramidNodeInfo& b) 
{
    if (a.level != b.level) 
    {
        return a.level < b.level;
    }
    if (a.type == "root" && b.type != "root") return true;
    if (a.type != "root" && b.type == "root") return false;
    if (a.type == "left" && b.type != "left") return true;
    if (a.type != "left" && b.type == "left") return false;
    return false;
}

void collectPyramidInfo(const std::vector<int>& data, int index, int level, std::vector<PyramidNodeInfo>& info, int parentValue = 0) 
{
    if (index >= data.size()) 
    {
        return;
    }

    PyramidNodeInfo currentNode;
    currentNode.value = data[index];
    currentNode.level = level;

    if (level == 0) 
    {
        currentNode.type = "root";
        currentNode.parentValue = 0;
    }
    else 
    {
        currentNode.parentValue = parentValue;
        if (index % 2 == 1) 
        {
            currentNode.type = "left";
        }
        else 
        {
            currentNode.type = "right";
        }
    }
    info.push_back(currentNode);

    collectPyramidInfo(data, 2 * index + 1, level + 1, info, data[index]);
    collectPyramidInfo(data, 2 * index + 2, level + 1, info, data[index]);
}

void print_pyramid(const std::vector<int>& data) 
{
    if (data.empty()) 
    {
        std::cout << "Pyramid is empty." << std::endl;
        return;
    }

    std::vector<PyramidNodeInfo> pyramidInfo;
    collectPyramidInfo(data, 0, 0, pyramidInfo, 0);

    std::sort(pyramidInfo.begin(), pyramidInfo.end(), comparePyramidNodes);

    for (const auto& node : pyramidInfo) 
    {
        if (node.type == "root") 
        {
            std::cout << node.level << " " << node.type << " " << node.value << std::endl;
        }
        else 
        {
            std::cout << node.level << " " << node.type << "(" << node.parentValue << ") " << node.value << std::endl;
        }
    }
}

int main() 
{
    std::vector<int> pyramidData = { 94, 67, 18, 44, 55, 12, 6, 42 };
    std::cout << "Initial array: ";
    for (int val : pyramidData) 
    {
        std::cout << val << " ";
    }
    std::cout << std::endl;
    std::cout << "Pyramid output:" << std::endl;
    print_pyramid(pyramidData);
    std::cout << std::endl;

   
    return 0;
}