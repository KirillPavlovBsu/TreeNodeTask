// Interview.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <vector>
#include <map>
#include <unordered_map>
#include <set>
#include <unordered_set>
#include <array>
#include <algorithm>
#include <numeric>
#include <functional>
#include <string>


struct TreeNode
{
  int value;
  TreeNode *left;
  TreeNode *right;
  TreeNode(int x) : value(x), left(NULL), right(NULL) {};
};

std::vector<std::string> StoreTreeByLevel(TreeNode* root)
{
  TreeNode *currentNode = root;
  std::vector<std::string> levelList{};
  std::vector<TreeNode *> curLevel{};
  //std::vector<TreeNode *> nextLevel{};

  if (!root)
  {
    return levelList;
  }

  curLevel.push_back(root);
  levelList.push_back(std::to_string(root->value));

  while (true)
  {
    std::vector<TreeNode *> nextLevel{};
    for (auto node : curLevel)
    {
        if (node->left)
            nextLevel.push_back(node->left);

        if (node->right)
            nextLevel.push_back(node->right);
    }

    if (!nextLevel.empty())
    {
        for (auto node : curLevel)
        {
            if (node->left)
              levelList.push_back(std::to_string(node->left->value));
            else
              levelList.push_back("null");

            if (node->right)
              levelList.push_back(std::to_string(node->right->value));
            else
              levelList.push_back("null");
        }

		curLevel = nextLevel;
    }
    else
    {
		break;
    }
  }

  return levelList;
}

TreeNode* ReconstructBinaryTreeByStringList(std::vector<std::string>& levelStr)
{
	if (levelStr.empty()) return nullptr;
	if (levelStr.size() % 2 == 0)
	{
		std::cout << "The list is ill-formed - it's length cannot be even.\n";
		return nullptr;
	}

	int nodeCount = 0;
	int rootsCount = 1;

	TreeNode* rootNode = new TreeNode(std::stoi(levelStr.at(0)));
	std::vector<TreeNode*> nodeList{};
	nodeList.push_back(rootNode);
	/*nodeCount++;*/
	
	while (levelStr.size() >= rootsCount + 2)
	{
		if (levelStr.at(rootsCount) != "null")
		{
			TreeNode* leftNode = new TreeNode(std::stoi(levelStr.at(rootsCount)));
			nodeList.at(nodeCount)->left = leftNode;
			nodeList.push_back(leftNode);
		}
		if (levelStr.at(rootsCount + 1) != "null")
		{
			TreeNode* rightNode = new TreeNode(std::stoi(levelStr.at(rootsCount + 1)));
			nodeList.at(nodeCount)->right = rightNode;
			nodeList.push_back(rightNode);
		}

		nodeCount++;
		rootsCount += 2;
	}

	return nodeList.at(0);
}

int main() {
	//======= PART 1 =======
	//case1
	TreeNode *node1 = new TreeNode(1);
	TreeNode *node2 = new TreeNode(2);
	TreeNode *node3 = new TreeNode(3);
	node1->left = node2;
	node1->right = node3;
	TreeNode *node4 = new TreeNode(4);
	TreeNode *node5 = new TreeNode(5);
	node3->left = node4;
	node3->right = node5;

	std::vector<std::string> result = StoreTreeByLevel(node1);

	//case2
	std::vector<std::string> result1 = StoreTreeByLevel(nullptr);

	//case3
	TreeNode* Node1 = new TreeNode(1);
	TreeNode* Node2 = new TreeNode(2);
	TreeNode* Node3 = new TreeNode(3);
	Node1->left = Node2;
	Node1->right = Node3;
	TreeNode* Node4 = new TreeNode(4);
	Node3->left = Node4;
	TreeNode* Node5 = new TreeNode(5);
	TreeNode* Node6 = new TreeNode(6);
	Node4->left = Node5;
	Node4->right = Node6;

	std::vector<std::string> result2 = StoreTreeByLevel(Node1);


	//Output
	std::cout << "Case 1: [ ";
	for (auto node : result)
	{
		std::cout << node << " ";
	}
	std::cout << "]\n";

	std::cout << "Case 2: [ ";
	for (auto node : result1)
	{
		std::cout << node << " ";
	}
	std::cout << "]\n";

	std::cout << "Case 3: [ ";
	for (auto node : result2)
	{
		std::cout << node << " ";
	}
	std::cout << "]\n";


	//======= PART 2 =======
	std::cout << "\n\t\tPART 2 \n";
	TreeNode* fromString1 = ReconstructBinaryTreeByStringList(result);
	std::vector<std::string> check1 = StoreTreeByLevel(fromString1);

	TreeNode* fromString2 = ReconstructBinaryTreeByStringList(result1);
	std::vector<std::string> check2 = StoreTreeByLevel(fromString2);

	TreeNode* fromString3 = ReconstructBinaryTreeByStringList(result2);
	std::vector<std::string> check3 = StoreTreeByLevel(fromString3);

	std::vector<std::string> customString({ "1", "2", "3", "4", "null", "5", "6", "7", "null", "null", "8", "null", "null", "9", "10", "11", "12"});
	TreeNode* fromCustomString = ReconstructBinaryTreeByStringList(customString);
	std::vector<std::string> check4 = StoreTreeByLevel(fromCustomString);


	//Output
	std::cout << "Case 1: [ ";
	for (auto node : check1)
	{
		std::cout << node << " ";
	}
	std::cout << "]\n";

	std::cout << "Case 2: [ ";
	for (auto node : check2)
	{
		std::cout << node << " ";
	}
	std::cout << "]\n";

	std::cout << "Case 3: [ ";
	for (auto node : check3)
	{
		std::cout << node << " ";
	}
	std::cout << "]\n";

	std::cout << "Case 4: [ ";
	for (auto node : check4)
	{
		std::cout << node << " ";
	}
	std::cout << "]\n";
}
