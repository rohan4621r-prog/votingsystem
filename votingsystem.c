#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* ─── Constants ─── */
#define MAX_CANDIDATES  10
#define MAX_VOTERS      100
#define MAX_NAME_LEN    50
#define MAX_ID_LEN      20
#define DATA_FILE       "voting_data.txt"

/* ─── Structs ─── */
typedef struct {
    int  id;
    char name[MAX_NAME_LEN];
    int  votes;
} Candidate;

typedef struct {
    char voter_id[MAX_ID_LEN];
    int  has_voted;
} Voter;

/* ─── Global Data ─── */
Candidate candidates[MAX_CANDIDATES];
Voter     voters[MAX_VOTERS];
int       num_candidates = 0;
int       num_voters     = 0;
int       voting_open    = 0;

/* ─── Utility ─── */
void clear_input(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void print_line(char ch, int len) {
    for (int i = 0; i < len; i++) putchar(ch);
    putchar('\n');
}

void print_header(const char *title) {
    printf("\n");
    print_line('=', 55);
    printf("   %s\n", title);
    print_line('=', 55);
}

/* Simple hash: sum of ASCII values of voter ID (for demo) */
unsigned int hash_voter_id(const char *id) {
    unsigned int h = 0;
    while (*id) h = h * 31 + (unsigned char)(*id++);
    return h;
}

/* ─── Candidate Functions ─── */
void add_candidate(void) {
    if (num_candidates >= MAX_CANDIDATES) {
        printf("  [!] Maximum candidate limit (%d) reached.\n", MAX_CANDIDATES);
        return;
    }
    if (voting_open) {
        printf("  [!] Cannot add candidates while voting is open.\n");
        return;
    }

    print_header("ADD CANDIDATE");
    printf("  Enter candidate name: ");
    char name[MAX_NAME_LEN];
    fgets(name, MAX_NAME_LEN, stdin);
    name[strcspn(name, "\n")] = '\0';

    if (strlen(name) == 0) {
        printf("  [!] Name cannot be empty.\n");
        return;
    }

    /* Check duplicate */
    for (int i = 0; i < num_candidates; i++) {
        if (strcasecmp(candidates[i].name, name) == 0) {
            printf("  [!] Candidate '%s' already exists.\n", name);
            return;
        }
    }

    candidates[num_candidates].id    = num_candidates + 1;
    strncpy(candidates[num_candidates].name, name, MAX_NAME_LEN - 1);
    candidates[num_candidates].votes = 0;
    num_candidates++;

    printf("  [+] Candidate '%s' added successfully (ID: %d).\n",
           name, num_candidates);
}

void list_candidates(void) {
    print_header("CANDIDATE LIST");
    if (num_candidates == 0) {
        printf("  No candidates registered yet.\n");
        return;
    }
    printf("  %-5s  %-30s  %s\n", "ID", "Name", "Votes");
    print_line('-', 50);
    for (int i = 0; i < num_candidates; i++) {
        printf("  %-5d  %-30s  %d\n",
               candidates[i].id,
               candidates[i].name,
               candidates[i].votes);
    }
}

/* ─── Voter Registration ─── */
void register_voter(void) {
    if (num_voters >= MAX_VOTERS) {
        printf("  [!] Maximum voter limit (%d) reached.\n", MAX_VOTERS);
        return;
    }

    print_header("REGISTER VOTER");
    printf("  Enter voter ID (e.g., student roll number): ");
    char vid[MAX_ID_LEN];
    fgets(vid, MAX_ID_LEN, stdin);
    vid[strcspn(vid, "\n")] = '\0';

    if (strlen(vid) == 0) {
        printf("  [!] Voter ID cannot be empty.\n");
        return;
    }

    /* Check duplicate */
    for (int i = 0; i < num_voters; i++) {
        if (strcmp(voters[i].voter_id, vid) == 0) {
            printf("  [!] Voter ID '%s' is already registered.\n", vid);
            return;
        }
    }

    strncpy(voters[num_voters].voter_id, vid, MAX_ID_LEN - 1);
    voters[num_voters].has_voted = 0;
    num_voters++;
    printf("  [+] Voter '%s' registered successfully.\n", vid);
}

/* ─── Voting ─── */
void open_voting(void) {
    if (num_candidates < 2) {
        printf("  [!] Need at least 2 candidates to open voting.\n");
        return;
    }
    if (num_voters == 0) {
        printf("  [!] No voters registered.\n");
        return;
    }
    voting_open = 1;
    print_header("VOTING SESSION");
    printf("  [*] Voting is now OPEN!\n");
}

void close_voting(void) {
    voting_open = 0;
    printf("  [*] Voting session CLOSED.\n");
}

void cast_vote(void) {
    if (!voting_open) {
        printf("  [!] Voting is not currently open.\n");
        return;
    }

    print_header("CAST YOUR VOTE");
    printf("  Enter your Voter ID: ");
    char vid[MAX_ID_LEN];
    fgets(vid, MAX_ID_LEN, stdin);
    vid[strcspn(vid, "\n")] = '\0';

    /* Find voter */
    int voter_idx = -1;
    for (int i = 0; i < num_voters; i++) {
        if (strcmp(voters[i].voter_id, vid) == 0) {
            voter_idx = i;
            break;
        }
    }

    if (voter_idx == -1) {
        printf("  [!] Voter ID '%s' not found. Please register first.\n", vid);
        return;
    }

    /* Check already voted */
    if (voters[voter_idx].has_voted) {
        printf("  [!] You have already voted. Each person gets ONE vote only.\n");
        return;
    }

    /* Show candidates */
    printf("\n  %-5s  %-30s\n", "No.", "Candidate");
    print_line('-', 38);
    for (int i = 0; i < num_candidates; i++)
        printf("  %-5d  %s\n", candidates[i].id, candidates[i].name);

    printf("\n  Enter candidate number to vote for: ");
    int choice;
    if (scanf("%d", &choice) != 1) {
        printf("  [!] Invalid input.\n");
        clear_input();
        return;
    }
    clear_input();

    if (choice < 1 || choice > num_candidates) {
        printf("  [!] Invalid candidate number.\n");
        return;
    }

    /* Record vote */
    candidates[choice - 1].votes++;
    voters[voter_idx].has_voted = 1;

    /* Use hash for display (simulates validation logic) */
    unsigned int h = hash_voter_id(vid);
    printf("  [+] Vote cast for '%s'. (Token: %u)\n",
           candidates[choice - 1].name, h % 9999);
}

/* ─── Results ─── */
void announce_results(void) {
    print_header("ELECTION RESULTS");

    if (num_candidates == 0) {
        printf("  No candidates to display.\n");
        return;
    }

    int total_votes = 0;
    for (int i = 0; i < num_candidates; i++)
        total_votes += candidates[i].votes;

    printf("  Total votes cast : %d / %d registered voters\n\n",
           total_votes, num_voters);

    /* Sort by votes (bubble sort) */
    Candidate sorted[MAX_CANDIDATES];
    memcpy(sorted, candidates, num_candidates * sizeof(Candidate));
    for (int i = 0; i < num_candidates - 1; i++)
        for (int j = 0; j < num_candidates - i - 1; j++)
            if (sorted[j].votes < sorted[j + 1].votes) {
                Candidate tmp = sorted[j];
                sorted[j]     = sorted[j + 1];
                sorted[j + 1] = tmp;
            }

    printf("  %-5s  %-25s  %-8s  %s\n", "Rank", "Candidate", "Votes", "Share");
    print_line('-', 55);
    for (int i = 0; i < num_candidates; i++) {
        float pct = (total_votes > 0)
                  ? (100.0f * sorted[i].votes / total_votes)
                  : 0.0f;
        printf("  %-5d  %-25s  %-8d  %.1f%%\n",
               i + 1, sorted[i].name, sorted[i].votes, pct);
    }

    /* Winner announcement */
    print_line('=', 55);
    if (total_votes == 0) {
        printf("  No votes have been cast yet.\n");
    } else if (num_candidates >= 2 &&
               sorted[0].votes == sorted[1].votes) {
        printf("  ** It's a TIE between '%s' and '%s'! **\n",
               sorted[0].name, sorted[1].name);
    } else {
        printf("  ** WINNER: %s with %d votes (%.1f%%) **\n",
               sorted[0].name, sorted[0].votes,
               100.0f * sorted[0].votes / total_votes);
    }
    print_line('=', 55);
}

/* ─── File Save / Load ─── */
void save_data(void) {
    FILE *fp = fopen(DATA_FILE, "w");
    if (!fp) { printf("  [!] Could not open file for saving.\n"); return; }

    fprintf(fp, "%d\n", num_candidates);
    for (int i = 0; i < num_candidates; i++)
        fprintf(fp, "%d|%s|%d\n",
                candidates[i].id, candidates[i].name, candidates[i].votes);

    fprintf(fp, "%d\n", num_voters);
    for (int i = 0; i < num_voters; i++)
        fprintf(fp, "%s|%d\n", voters[i].voter_id, voters[i].has_voted);

    fclose(fp);
    printf("  [+] Data saved to '%s'.\n", DATA_FILE);
}

void load_data(void) {
    FILE *fp = fopen(DATA_FILE, "r");
    if (!fp) { printf("  [!] No saved data found.\n"); return; }

    fscanf(fp, "%d\n", &num_candidates);
    for (int i = 0; i < num_candidates; i++)
        fscanf(fp, "%d|%49[^|]|%d\n",
               &candidates[i].id, candidates[i].name, &candidates[i].votes);

    fscanf(fp, "%d\n", &num_voters);
    for (int i = 0; i < num_voters; i++)
        fscanf(fp, "%19[^|]|%d\n", voters[i].voter_id, &voters[i].has_voted);

    fclose(fp);
    printf("  [+] Data loaded from '%s'.\n", DATA_FILE);
}

/* ─── Main Menu ─── */
void print_menu(void) {
    print_header("VOTING MANAGEMENT SYSTEM");
    printf("  Status: Voting is %s\n\n", voting_open ? "OPEN" : "CLOSED");
    printf("  [1] Add Candidate\n");
    printf("  [2] List Candidates\n");
    printf("  [3] Register Voter\n");
    printf("  [4] Open Voting Session\n");
    printf("  [5] Cast Vote\n");
    printf("  [6] Close Voting Session\n");
    printf("  [7] View Results\n");
    printf("  [8] Save Data\n");
    printf("  [9] Load Data\n");
    printf("  [0] Exit\n");
    print_line('-', 55);
    printf("  Choice: ");
}

int main(void) {
    int choice;

    printf("\n  Welcome to the Voting Management System!\n");
    printf("  Designed for school/college internal elections.\n");

    while (1) {
        print_menu();

        if (scanf("%d", &choice) != 1) {
            clear_input();
            printf("  [!] Invalid input. Enter a number.\n");
            continue;
        }
        clear_input();

        switch (choice) {
            case 1: add_candidate();   break;
            case 2: list_candidates(); break;
            case 3: register_voter();  break;
            case 4: open_voting();     break;
            case 5: cast_vote();       break;
            case 6: close_voting();    break;
            case 7: announce_results();break;
            case 8: save_data();       break;
            case 9: load_data();       break;
            case 0:
                printf("\n  Goodbye! Results have been finalized.\n\n");
                return 0;
            default:
                printf("  [!] Invalid option. Try again.\n");
        }
    }
}