#ifndef CLASSIFICATION_TREE_H
#define CLASSIFICATION_TREE_H

#include "../1- arrays_linkedlist/storage.h"
#include "../2- stack/suspicious_stack.h"
#include "../5- sorting/ranking.h"

// ---------------- Node for BST ----------------
typedef struct TreeNode {
    UserStats* user;            // Pointer to user stats
    struct TreeNode* left;
    struct TreeNode* right;
} TreeNode;

// ---------------- Classification Tree ----------------
typedef struct {
    TreeNode* root;
} ClassificationTree;

// ---------------- Core Functions ----------------

// Initialize the tree
void initClassificationTree(ClassificationTree* tree);

// Insert a user node (standard BST insertion by fail count)
TreeNode* insertUserNode(TreeNode* root, UserStats* user);

// Build a balanced BST from a sorted array of UserStats (Module 5)
TreeNode* buildBalancedBSTFromUserStats(UserStats* stats, int start, int end);

// Traverse tree and classify users according to Module 2 logic
void classifyUsers(TreeNode* root, SuspiciousTracker* tracker, 
                   int normalThreshold, int suspiciousThreshold, int attackThreshold);

// Print the tree in-order with classification
void printClassificationTree(TreeNode* root);

// Free all tree nodes
void freeClassificationTree(TreeNode* root);

#endif