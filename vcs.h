#ifndef VCS_H
#define VCS_H

#include <time.h>

#define TIME_STR_LEN 20
#define FILENAME_LEN 50

// Structure for a version node
typedef struct VersionNode {
    int version_id;
    char filename[FILENAME_LEN];   // store filename instead of content
    char timestamp[TIME_STR_LEN];
    struct VersionNode* next;
} VersionNode;

// Version control system structure
typedef struct {
    VersionNode* head;
    VersionNode* current;
    int next_version_id;
} VersionControlSystem;

// Function prototypes
void init_vcs(VersionControlSystem* vcs);
void save_version(VersionControlSystem* vcs, const char* content);
void revert_to_version(VersionControlSystem* vcs, int version_id);
void compare_versions(VersionControlSystem* vcs, int version1, int version2);
void display_version_history(VersionControlSystem* vcs);
void edit_current_version(VersionControlSystem* vcs);
void search_versions(VersionControlSystem* vcs, const char* keyword);
void delete_version(VersionControlSystem* vcs, int version_id);
void free_vcs(VersionControlSystem* vcs);

#endif
