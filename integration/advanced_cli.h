#ifndef ADVANCED_CLI_H
#define ADVANCED_CLI_H

// --- [ VISUAL THEME ] ---
#define LOGO_BLUE    "\x1b[38;2;70;102;180m"
#define BRAND_VIOLET "\x1b[38;2;181;168;239m"
#define NAVY         "\x1b[38;5;18m"  
#define ASH          "\x1b[38;5;252m" 
#define WHITE        "\x1b[1;37m"     
#define SLATE        "\x1b[37m"       
#define RESET        "\x1b[0m"
#define BOLD         "\x1b[1m"
#define RED          "\x1b[1;31m"
#define GREEN        "\x1b[1;32m"
#define YELLOW       "\x1b[1;33m"
#define CYAN         "\x1b[1;36m"
#define COBALT       "\x1b[1;34m"
#define INDIGO       BRAND_VIOLET

// --- [ MODULE IMPORTS ] ---
// We use relative paths based on the -I includes in Makefile
#include "../modules/1- arrays_linkedlist/storage.h"
#include "../modules/2- stack/suspicious_stack.h"
#include "../modules/3- queue/login_queue.h"
#include "../modules/4- searching/blacklist.h"
#include "../modules/5- sorting/ranking.h"
#include "../modules/6- trees/classification_tree.h"
#include "../modules/7- graphs/attack_graph.h"
#include "benchmarking/benchmarking.h" // Added for Module 8

// --- [ UI FUNCTIONS ] ---
void clear_screen();
void show_loading_bar();
void print_exploit_banner();
void print_help_guide();

// --- [ MODULE MENUS ] ---
void menu_module_storage(LoginStorage* s);
void menu_module_stacks(SuspiciousTracker* tracker);
void menu_module_queues(LoginQueue* highRiskQ);
void menu_module_search(LoginStorage* s, SuspiciousTracker* tracker, Blacklist* bl);
void menu_module_sorting(LoginStorage* s);
void menu_module_trees(LoginStorage* s, SuspiciousTracker* t);
void menu_module_graph(AttackGraph* g);
void menu_module_benchmarks(); // Benchmark Option

#endif
