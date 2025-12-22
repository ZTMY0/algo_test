#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h> 
#include <unistd.h> 
#include "advanced_cli.h"

typedef struct {
    char name[20];
    double time_us;
} AlgoResult;


// ---------- HELPERS ----------
void clear_screen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

#define PAUSE() do { printf(SLATE "\nPress Enter..." RESET); getchar(); getchar(); } while(0)

static int read_int() {
    int x;
    if (scanf("%d", &x) != 1) {
        while (getchar() != '\n') {
            /* discard invalid input */
        }
        return -1;
    }
    return x;
}

static void screen(const char* title) {
    clear_screen();
    print_exploit_banner();
    if (title) printf("%s%s\n%s", BOLD, title, RESET);
}

double get_micro_time() {
    #ifdef _WIN32
        LARGE_INTEGER frequency, start;
        QueryPerformanceFrequency(&frequency);
        QueryPerformanceCounter(&start);
        return (double)start.QuadPart * 1000000.0 / frequency.QuadPart;
    #else
        struct timespec ts;
        clock_gettime(CLOCK_MONOTONIC, &ts);
        return (ts.tv_sec * 1000000.0) + (ts.tv_nsec / 1000.0);
    #endif
}

// ---------- BANNER / LOADING ----------
void print_exploit_banner() {
    printf(LOGO_BLUE "\n"
    " ███╗   ███╗ █████╗ ██╗     ██████╗ ███████╗████████╗\n"
    " ████╗ ████║██╔══██╗██║     ██╔══██╗██╔════╝╚══██╔══╝\n"
    " ██╔████╔██║███████║██║     ██║  ██║█████╗     ██║   \n"
    " ██║╚██╔╝██║██╔══██║██║     ██║  ██║██╔══╝     ██║   \n"
    " ██║ ╚═╝ ██║██║  ██║███████╗██████╔╝███████╗   ██║   \n"
    " ╚═╝     ╚═╝╚═╝  ╚═╝╚══════╝╚═════╝ ╚══════╝   ╚═╝   \n" RESET);
    printf(BRAND_VIOLET "\n [ BRUTE-FORCE DETECTION SYSTEM ]" RESET "\n");
    printf(WHITE " Data Structures & Algorithms Implementation\n" RESET);
    printf(ASH " ┌──[ MADE BY: EQUIPE EKIP ]───────────────────────────────┐\n" RESET);
    printf(ASH " │ Members : @ZTMY0, @amiroxx12, @iliasszrq, @LahssainiReda│\n" RESET);
    printf(ASH " └─────────────────────────────────────────────────────────┘\n" RESET);
}

void show_loading_bar() {
    printf(ASH " [░] Booting up system... " RESET);
    for (int i = 0; i <= 20; i++) {
        printf(BRAND_VIOLET "\r [░] Loading: [ " RESET);
        for (int j = 0; j < i; j++) printf(WHITE "█" RESET);
        for (int j = i; j < 20; j++) printf(" ");
        printf(BRAND_VIOLET " ] %d%% " RESET, i * 5);
        fflush(stdout);
        usleep(20000); 
    }
    printf(WHITE "\n [*] SYSTEM ONLINE.\n" RESET);
}

// ---------- MAIN MENU ----------
void print_help_guide() {
    printf(WHITE "\n--- [ MAIN MENU ] ---\n" RESET);
    printf(COBALT " [1] LOGS    " RESET ASH " >> view & filter records\n" RESET);
    printf(COBALT " [2] STACKS  " RESET ASH " >> analyze user history\n" RESET);
    printf(COBALT " [3] QUEUES  " RESET ASH " >> manage login traffic\n" RESET);
    printf(INDIGO " [4] SEARCH  " RESET ASH " >> check blacklist\n" RESET);
    printf(INDIGO " [5] SORT    " RESET ASH " >> algorithm showdown\n" RESET);
    printf(INDIGO " [6] TREES   " RESET ASH " >> classify user risk\n" RESET);
    printf(BOLD INDIGO " [7] GRAPH   " RESET ASH " >> simulate attack spread\n" RESET);
    printf(BOLD CYAN   " [8] BENCH   " RESET ASH " >> run benchmarks\n" RESET);
    printf(RED    " [0] EXIT    " RESET ASH " >> logout\n" RESET);
    printf(WHITE "---------------------\n" RESET);
}

// ---------- MODULE 1: LOGS ----------
void menu_module_storage(LoginStorage* s) {
    char buf[100];
    int choice;

    while (1) {
        screen("\n >> MODULE 1: DATA LOGS");
        printf(ASH
            "  1. Show Top 50 Records\n"
            "  2. Search by Username\n"
            "  3. Search by IP\n"
            "  4. Quick Stats\n"
            RED "  0. Back\n" RESET);
        printf(COBALT "vault@ekip# " RESET);

        choice = read_int();
        if (choice == 0) break;
        if (choice < 0) continue;

        if (choice == 4) {
            int success=0, fail=0;
            for(int i=0;i<s->arraySize;i++)
                strcmp(s->recordsArray[i].status,"SUCCESS")==0?success++:fail++;
            printf(INDIGO "\n[ DATABASE STATS ]\n" RESET);
            printf(ASH "Total Logins:      " WHITE "%d\n" RESET, s->arraySize);
            printf(ASH "Successful:        " GREEN "%d\n" RESET, success);
            printf(ASH "Failed Attempts:   " RED "%d\n" RESET, fail);
            PAUSE(); continue;
        }

        if(choice==2){ printf(ASH "Enter Username: " RESET); scanf("%s",buf); }
        if(choice==3){ printf(ASH "Enter IP: " RESET); scanf("%s",buf); }

        printf(WHITE "\n--- [ SEARCH RESULTS ] ---\n" RESET);
        printf(BOLD ASH "%-20s | %-15s | %-10s | %-15s\n" RESET,
               "TIMESTAMP","USER","STATUS","IP");
        printf(NAVY "----------------------------------------------------------------------\n" RESET);

        int shown=0;
        for(int i=0;i<s->arraySize;i++){
            LoginRecord* r=&s->recordsArray[i];
            int ok=(choice==1 && shown<50) ||
                   (choice==2 && strcmp(r->username,buf)==0) ||
                   (choice==3 && strcmp(r->ip,buf)==0);
            if(ok){
                char* c=strcmp(r->status,"FAIL")==0?RED:GREEN;
                printf(NAVY "%-20s" RESET " | " WHITE "%-15s" RESET
                       " | %s%-10s" RESET " | %s\n",
                       r->timestamp,r->username,c,r->status,r->ip);
                shown++;
            }
        }
        PAUSE();
    }
}

// ---------- MODULE 2: STACKS ----------
void menu_module_stacks(SuspiciousTracker* tracker) {
    screen("\n >> MODULE 2: USER ACTIVITY STACKS");
    printf(WHITE "\n--- [ SUSPICIOUS USERS ANALYSIS ] ---\n" RESET);
    printf(ASH "Threshold: %d consecutive failures\n\n" RESET, tracker->k);
    
    // Table Header
    printf(BOLD ASH "%-15s | %-12s | %-10s | %-20s\n" RESET, 
           "USER ID", "CURRENT STRK", "MAX STRK", "STATUS/REASON");
    printf(NAVY "--------------------------------------------------------------------------\n" RESET);

    int found = 0;
    for (int i = 0; i < tracker->numUsers; i++) {
        UserStack* stack = &tracker->stacks[i];
        
        // We only show users who are actually flagged as suspicious
        if (checkSuspicious(stack)) {
            found = 1;
            
            // Determine color based on how far over the threshold they are
            char* streakColor = (stack->maxConsecutiveFails > tracker->k * 2) ? RED : YELLOW;
            
            printf(WHITE "%-15s" RESET " | " 
                   ASH "%-12d" RESET " | " 
                   "%s%-10d" RESET " | " 
                   RED "[FLAGGED]" RESET " %s\n",
                   stack->username,
                   stack->consecutiveFails,     // Their current ongoing streak
                   streakColor,
                   stack->maxConsecutiveFails,  // Their all-time record streak
                   stack->maxConsecutiveFails >= tracker->k ? "(!)" : "");
        }
    }

    if (!found) {
        printf(GREEN " [+] No suspicious users found. All users below threshold %d.\n" RESET, tracker->k);
    } else {
        printf(NAVY "--------------------------------------------------------------------------\n" RESET);
        printf(ASH " Note: 'MAX STRK' represents the longest burst of failed logins detected.\n" RESET);
    }
    
    PAUSE();
}

// ---------- MODULE 3: QUEUES ----------
void menu_module_queues(LoginQueue* q) {
    int choice; LoginRecord r;
    while(1){
        screen("\n >> MODULE 3: LOGIN QUEUE");
        printf(ASH "  1. Show High-Priority Queue\n  2. Process Next User\n" RED "  0. Back\n" RESET);
        printf(COBALT "triage@ekip# " RESET);

        choice = read_int();
        if(choice==0) break;
        if(choice<0) continue;

        if(choice==1){
            printf("\n" WHITE "--- [ WAITING LIST ] ---" RESET "\n");
            printf(ASH "Total Waiting: %d\n" RESET, q->size);
            QueueNode* curr=q->front; int c=0;
            while(curr && c<15){
                printf(RED " [%02d] %s" ASH " (IP: %s) - %s\n" RESET, c+1,curr->record.username,curr->record.ip,curr->record.timestamp);
                curr=curr->next; c++;
            }
        }
        else if(choice==2){
            if(dequeue(q,&r)) printf(GREEN "\n [!] PROCESSED: User %s (IP: %s) removed from queue.\n" RESET,r.username,r.ip);
            else printf(ASH "\n [?] Queue is empty.\n" RESET);
        }
        PAUSE();
    }
}

// ---------- MODULE 4: SEARCH ----------
void menu_module_search(LoginStorage* s, SuspiciousTracker* tracker, Blacklist* bl){
    int choice; char buf[100]; (void)s;(void)tracker;
    while(1){
        screen("\n >> MODULE 4: BLACKLIST CHECK");
        printf(ASH "  1. Check if User is Banned\n  2. List All Banned Users\n" RED "  0. Back\n" RESET);
        printf(INDIGO "lookup@ekip# " RESET);

        choice = read_int();
        if(choice==0) break;
        if(choice<0) continue;

        if(choice==1){
            printf(ASH "Enter Username/IP: " RESET); scanf("%s",buf);
            if(isBlacklistedBinary(bl,buf)) printf(RED "\n [!] ALERT: '%s' is in the BLACKLIST.\n" RESET,buf);
            else printf(GREEN "\n [+] CLEAN: '%s' is not blacklisted.\n" RESET,buf);
        } else if(choice==2){
            printf(WHITE "\n--- [ BLACKLISTED USERS ] ---\n" RESET);
            BlacklistNode* curr=bl->head; int count=0;
            while(curr){ printf(RED " [%03d] %s\n" RESET,count++,curr->username); curr=curr->next; }
        }
        PAUSE();
    }
}

// ---------- MODULE 5: SORTING ----------
void menu_module_sorting(LoginStorage* s){
    screen("\n--- [ ALGORITHM SHOWDOWN ] ---");
    int count; UserStats* original=buildUserStats(s,&count);
    if(count==0){ printf(RED " [!] No data to sort.\n" RESET); if(original) free(original); PAUSE(); return; }
    printf(GREEN " [OK] Dataset Loaded: %d records.\n" RESET,count);
    printf(ASH "      Comparaison in progress... Calculating winners...\n\n" RESET);

    UserStats *arr_temp=malloc(count*sizeof(UserStats)); AlgoResult results[4]; double start,end;

    memcpy(arr_temp,original,count*sizeof(UserStats)); start=get_micro_time(); bubbleSort(arr_temp,count); end=get_micro_time();
    strcpy(results[0].name,"Bubble Sort"); results[0].time_us=end-start;

    memcpy(arr_temp,original,count*sizeof(UserStats)); start=get_micro_time(); insertionSort(arr_temp,count); end=get_micro_time();
    strcpy(results[1].name,"Insertion Sort"); results[1].time_us=end-start;

    memcpy(arr_temp,original,count*sizeof(UserStats)); start=get_micro_time(); mergeSort(arr_temp,0,count-1); end=get_micro_time();
    strcpy(results[2].name,"Merge Sort"); results[2].time_us=end-start;

    memcpy(arr_temp,original,count*sizeof(UserStats)); start=get_micro_time(); quickSort(arr_temp,0,count-1); end=get_micro_time();
    strcpy(results[3].name,"Quick Sort"); results[3].time_us=end-start;

    // Sort results by time
    for(int i=0;i<3;i++) for(int j=0;j<3-i;j++) if(results[j].time_us>results[j+1].time_us){
        AlgoResult temp=results[j]; results[j]=results[j+1]; results[j+1]=temp;
    }

    printf(WHITE "=== [ PERFORMANCE LEADERBOARD ] ===\n" RESET);
    printf(NAVY "-----------------------------------\n" RESET);
    printf(YELLOW " [1st] %-15s (WINNER)\n" RESET,results[0].name);
    printf(WHITE  " [2nd] %-15s\n" RESET,results[1].name);
    printf(ASH    " [3rd] %-15s\n" RESET,results[2].name);
    printf(RED    " [4th] %-15s (SLOWEST)\n" RESET,results[3].name);
    printf(NAVY "-----------------------------------\n" RESET);

    printf(WHITE "\n=== TOP 5 MOST DANGEROUS USERS ===\n" RESET);
    for(int i=0;i<5 && i<count;i++)
        printf(RED " #%d: %-15s (Fails: %d)\n" RESET,i+1,arr_temp[i].username,arr_temp[i].failedLogins);

    free(original); free(arr_temp);
    PAUSE();
}

// ---------- MODULE 6: TREES ----------
void customTreeVisualize(TreeNode* root, SuspiciousTracker* t,int* safe,int* susp,int* attack){
    if(!root) return;
    customTreeVisualize(root->left,t,safe,susp,attack);
    int idx=findUserStackIndex(t,root->user->username);
    if(idx!=-1){
        UserStack* stack=&t->stacks[idx];
        if(stack->maxConsecutiveFails>=5){ (*attack)++; printf(RED " [ATTACK] %-15s (Fails: %d)\n" RESET,stack->username,stack->maxConsecutiveFails);}
        else if(stack->maxConsecutiveFails>=3){ (*susp)++; printf(YELLOW " [SUSP. ] %-15s (Fails: %d)\n" RESET,stack->username,stack->maxConsecutiveFails);}
        else (*safe)++;
    } else (*safe)++;
    customTreeVisualize(root->right,t,safe,susp,attack);
}

void menu_module_trees(LoginStorage* s, SuspiciousTracker* t) {
    screen("\n >> MODULE 6: RISK CLASSIFICATION TREE");
    
    int count;
    UserStats* stats = buildUserStats(s, &count);
    
    if (count == 0) {
        printf(RED " [!] No log data found. Database is empty.\n" RESET);
        PAUSE();
        return;
    }

    // 1. Prepare the Data (Sort then Build Balanced BST)
    quickSort(stats, 0, count - 1);
    TreeNode* root = buildBalancedBSTFromUserStats(stats, 0, count - 1);

    // 2. Display Legend
    printf(ASH " Analyzing risk factors for %d users...\n" RESET, count);
    printf(WHITE " Legend: " GREEN "Safe" RESET " | " YELLOW "Suspicious" RESET " | " RED "Critical Threat\n" RESET);

    // 3. Print the Visual Tree
    printClassificationTree(root);

    // 4. Detailed Risk Summary
    int safe = 0, susp = 0, attack = 0;
    // We use your colleagues visualization helper to calculate the stats
    customTreeVisualize(root, t, &safe, &susp, &attack);

    printf(BOLD WHITE "\n [ RISK ASSESSMENT SUMMARY ]\n" RESET);
    printf(GREEN  "  ( ) Low Risk:        %d nodes\n" RESET, safe);
    printf(YELLOW "  (!) Suspicious:      %d nodes\n" RESET, susp);
    printf(RED    "  (X) High Threat:     %d nodes\n" RESET, attack);
    printf(ASH    " --------------------------------------\n" RESET);

    // Clean up
    freeClassificationTree(root);
    free(stats);
    
    PAUSE();
}

// ---------- MODULE 7: GRAPH ----------
void menu_module_graph(AttackGraph* g){
    int choice; char target[50];
    while(1){
        screen("\n >> MODULE 7: ATTACK GRAPH");
        printf(ASH "  1. Trace Spread from User\n  2. Analyze Entire Network\n" RED "  0. Back\n" RESET);
        printf(INDIGO "graph_lab@ekip# " RESET);

        choice = read_int();
        if(choice==0) break;
        if(choice<0) continue;

        if(choice==1){
            printf(ASH "Target User: " RESET); scanf("%s",target);
            int idx=findNodeIndex(g,target);
            if(idx==-1) printf(RED " [!] User '%s' not found in graph.\n" RESET,target);
            else printf(RED "\n [!] IMPACT: %d nodes compromised by %s\n" RESET,bfsSpreadCount(g,idx),target);
        } else if(choice==2){
            if(!g || g->numNodes==0){ printf(RED " [!] Graph is empty.\n" RESET); PAUSE(); continue; }
            printf(WHITE "\n--- [ NETWORK RISK REPORT ] ---\n" RESET);
            printf(BOLD ASH "%-20s | %-10s | %-18s\n" RESET,"USERNAME","REACH","RISK LEVEL");
            printf(NAVY "--------------------------------------------------\n" RESET);
            for(int i=0;i<g->numNodes;i++){
                int reach=bfsSpreadCount(g,i);
                float riskPercent=((float)reach/g->numNodes)*100.0f;
                char *riskColor=GREEN,*riskLabel="Low";
                if(riskPercent>70.0f){ riskColor=RED; riskLabel="CRITICAL"; }
                else if(riskPercent>40.0f){ riskColor=YELLOW; riskLabel="High"; }
                else if(riskPercent>15.0f){ riskColor=CYAN; riskLabel="Medium"; }
                printf(WHITE "%-20s" RESET " | " ASH "%-10d" RESET " | %s%-12s" RESET " (%.1f%%)\n",
                       g->nodes[i].username,reach,riskColor,riskLabel,riskPercent);
            }
        }
        PAUSE();
    }
}

// ---------- MODULE 8: BENCHMARKS ----------
void menu_module_benchmarks(){
    screen("\n >> MODULE 8: BENCHMARKS");
    printf(ASH "Running full system diagnostics...\n" RESET);
    printf(NAVY "--------------------------------------------------\n" RESET);
    runAllBenchmarks("datasets/realistic_login_dataset.csv","integration/benchmarking/medium_dataset.csv");
    printf(NAVY "--------------------------------------------------\n" RESET);
    printf(GREEN " [OK] Tests Completed.\n" RESET);
    PAUSE();
}