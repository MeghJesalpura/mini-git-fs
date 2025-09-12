#ifndef file_hpp
#define file_hpp

#include <iostream>
#include <string>
#include <ctime>
#include <vector>
#include "treenode.hpp"
using namespace std;

class File{
    private:
        TreeNode* root;
        TreeNode* active_version;
        vector<TreeNode*> version_map;
        int total_versions;
        time_t modification_time;
    public:
        File();
        string read_file();
        void insert_file(string content);
        void update_file(string content);
        void snapshot_file(string message);
        void rollback_file();
        void rollback_file(int version_id);
        void history_file();
        int read_tot_versions();
        time_t read_modification_time();
};

#endif