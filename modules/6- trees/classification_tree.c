#include "classification_tree.h"
#include <stdio.h>
#include <stdlib.h>

// ANSI Color Codes for the Tree Visualization
#define RESET   "\033[0m"
#define RED     "\033[1;31m"
#define GREEN   "\033[1;32m"
#define YELLOW  "\033[1;33m"
#define CYAN    "\033[1;36m"
#define WHITE   "\033[1;37m"
#define ASH     "\033[0;90m"

void initClassificationTree(ClassificationTree* tree) {
    tree->root = NULL;
}


TreeNode* insertUserNode(TreeNode* root, UserStats* user) {
    if (!root) {
        TreeNode* node = malloc(sizeof(TreeNode));
        node->user = user;
        node->left = node->right = NULL;
        return node;
    }
    if (user->failedLogins < root->user->failedLogins) {
        root->left = insertUserNode(root->left, user);
    } else {
        root->right = insertUserNode(root->right, user);
    }
    return root;
}


TreeNode* buildBalancedBSTFromUserStats(UserStats* stats, int start, int end) {
    if (start > end) return NULL;
    int mid = start + (end - start) / 2;
    TreeNode* root = malloc(sizeof(TreeNode));
    root->user = &stats[mid];
    root->left = buildBalancedBSTFromUserStats(stats, start, mid - 1);
    root->right = buildBalancedBSTFromUserStats(stats, mid + 1, end);
    return root;
}


void classifyUsers(TreeNode* root, SuspiciousTracker* tracker,int normalThreshold, int suspiciousThreshold, int attackThreshold) {
    if (!root) return;

    classifyUsers(root->left, tracker, normalThreshold, suspiciousThreshold, attackThreshold);

    int idx = findUserStackIndex(tracker, root->user->username);
    if (idx != -1) {
        UserStack* stack = &tracker->stacks[idx];
        if (stack->maxConsecutiveFails >= attackThreshold)
            printf("%s: ATTACK\n", stack->username);
        else if (stack->maxConsecutiveFails >= suspiciousThreshold)
            printf("%s: SUSPICIOUS\n", stack->username);
        else
            printf("%s: NORMAL\n", stack->username);
    } else {
        printf("%s: NORMAL (not in tracker)\n", root->user->username);
    }

    classifyUsers(root->right, tracker, normalThreshold, suspiciousThreshold, attackThreshold);
}

// In-Order Print 

void freeClassificationTree(TreeNode* root) {
    if (!root) return;
    freeClassificationTree(root->left);
    freeClassificationTree(root->right);
    free(root);
}

// Recursive Helper
void printVisualTree(TreeNode* root, int level, int isLeft, char* prefix) {
    if (!root) return;

    char newPrefix[256];
    
    // Process Right Child (Upper part of display)
    sprintf(newPrefix, "%s%s", prefix, isLeft ? ASH "│   " RESET : "    ");
    printVisualTree(root->right, level + 1, 0, newPrefix);

    // Process Current Node
    printf("%s", prefix);
    printf(ASH "%s" RESET, isLeft ? "└── " : "┌── ");
    
    // Severity coloring
    if (root->user->failedLogins >= 10)
        printf(RED "[%s: %d Fails]" RESET "\n", root->user->username, root->user->failedLogins);
    else if (root->user->failedLogins >= 5)
        printf(YELLOW "[%s: %d Fails]" RESET "\n", root->user->username, root->user->failedLogins);
    else
        printf(GREEN "%s" RESET "\n", root->user->username);

    // Process Left Child (Lower part of display)
    sprintf(newPrefix, "%s%s", prefix, isLeft ? "    " : ASH "│   " RESET);
    printVisualTree(root->left, level + 1, 1, newPrefix);
}

// Wrapper Function
void printClassificationTree(TreeNode* root) {
    if (!root) {
        printf(RED " [!] Tree is empty. No user data to display.\n" RESET);
        return;
    }
    printf(CYAN "\n --- USER SECURITY HIERARCHY (BST) ---\n" RESET);
    printVisualTree(root, 0, 1, "");
    printf(ASH " --------------------------------------\n" RESET);
}
