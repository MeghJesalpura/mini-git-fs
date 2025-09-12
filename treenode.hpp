#ifndef treenode_hpp
#define treenode_hpp
#include <ctime>
#include <string>
#include <vector>
using namespace std;

class TreeNode{
    private:
        int version_id;
        string content;
        string message;
        time_t created_timestamp;
        time_t snapshot_timestamp;
        TreeNode* parent;
        vector<TreeNode*> children;
    
    public:
        TreeNode();
        int read_version_id();
        void set_version_id(int version_id);
        string read_content();
        bool is_snapshot();
        void add_content(string new_content);
        void update_content(string content);
        void create_snapshot(string message);
        TreeNode* read_parent();
        void set_parent(TreeNode* parent);
        void add_child(TreeNode* child);
        time_t read_timestamp();
        string read_message();
};

#endif