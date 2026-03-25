#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>
#include <map>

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

PyramidNodeInfo getNodeDescription(const std::vector<int>& data, int currentIndex) 
{
    if (currentIndex < 0 || currentIndex >= data.size()) 
    {
        return { -1, "invalid", -1, -1 };
    }

    std::vector<PyramidNodeInfo> pyramidInfo;
    collectPyramidInfo(data, 0, 0, pyramidInfo, 0);
    std::sort(pyramidInfo.begin(), pyramidInfo.end(), comparePyramidNodes);

    for (const auto& node : pyramidInfo) 
    {
        if (node.value == data[currentIndex]) 
        {
            return node;
        }
    }
    return { -1, "error", -1, data[currentIndex] };
}

void start_way(const std::vector<int>& data) 
{
    if (data.empty()) 
    {
        std::cout << "Pyramid is empty. Cannot start travel." << std::endl;
        return;
    }

    int currentIndex = 0;
    std::string command;

    while (true) 
    {
        PyramidNodeInfo currentNodeInfo = getNodeDescription(data, currentIndex);

        std::cout << "You are here: " << currentNodeInfo.level << " " << currentNodeInfo.type << (currentNodeInfo.type != "root" ? "(" + std::to_string(currentNodeInfo.parentValue) + ")" : "") << " " << currentNodeInfo.value << std::endl;
        std::cout << "Enter command (up, left, right, exit): ";
        std::cin >> command;

        if (command == "exit") 
        {
            std::cout << "Exiting program. Goodbye!" << std::endl;
            break;
        }

        int nextIndex = -1;
        std::string error_message = "";

        if (command == "up") 
        {
            if (currentIndex == 0) 
            {
                error_message = "Error! No parent element.";
            }
            else 
            {
                nextIndex = (currentIndex - 1) / 2;
            }
        }
        else if (command == "left") 
        {
            nextIndex = 2 * currentIndex + 1;
            if (nextIndex >= data.size()) 
            {
                error_message = "Error! No left child.";
            }
        }
        else if (command == "right") 
        {
            nextIndex = 2 * currentIndex + 2;
            if (nextIndex >= data.size()) 
            {
                error_message = "Error! No right child.";
            }
        }
        else 
        {
            std::cout << "Unknown command: " << command << std::endl;
            continue;
        }

        if (!error_message.empty()) 
        {
            std::cout << error_message << std::endl;
        }
        else 
        {
            currentIndex = nextIndex;
            std::cout << "Ok." << std::endl;
        }
    }
}

int main() 
{
    std::vector<std::vector<int>> testPyramids = 
    {
        {1, 3, 6, 5, 9, 8},
        {94, 67, 18, 44, 55, 12, 6, 42},
        {16, 11, 9, 10, 5, 6, 8, 1, 2, 4}
    };

    for (size_t i = 0; i < testPyramids.size(); ++i) 
    {
        std::cout << "--- Testing Pyramid " << i + 1 << " ---" << std::endl;
        std::cout << "Initial array: ";
        for (int val : testPyramids[i]) 
        {
            std::cout << val << " ";
        }
        std::cout << std::endl;
        std::cout << "Pyramid structure:" << std::endl;
        print_pyramid(testPyramids[i]);
        std::cout << std::endl;

        start_way(testPyramids[i]);
        std::cout << "-----------------------------" << std::endl << std::endl;
    }

    return 0;
}