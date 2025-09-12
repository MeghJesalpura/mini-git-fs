//file.cpp - need to implement the tree
#include "treenode.hpp"
#include "file.hpp"
#include <ctime>
using namespace std;

/*
TreeNode* root;
TreeNode* active_version;
vector<TreeNode*> version_map;
int total_versions;
*/

File::File(){
    TreeNode* root = new TreeNode;
    active_version = root;
    root -> create_snapshot("");
    modification_time = std::time(nullptr);
    total_versions = 1;
    version_map.push_back(active_version);
}
//for a general version - have the version_id = total_versions

string File::read_file(){
    return (active_version -> read_content());
}

void File::insert_file(string content){
    modification_time = std::time(nullptr);
    if(active_version -> is_snapshot()){
        //need to create a child
        TreeNode* child = new TreeNode();
        child -> set_version_id(total_versions);
        total_versions += 1;
        active_version -> add_child(child);
        child -> update_content(active_version -> read_content());
        child -> set_parent(active_version);
        active_version = child;
        active_version -> add_content(content);
        version_map.push_back(active_version);
    }
    else{
        //just append this content to the original content
        active_version -> add_content(content);
    }
}

void File::update_file(string content){
    modification_time = std::time(nullptr);
    if(active_version -> is_snapshot()){
        //need to create a child
        TreeNode* child = new TreeNode();
        child -> set_version_id(total_versions);
        child -> set_parent(active_version);
        total_versions += 1;
        active_version -> add_child(child);
        active_version = child;
        active_version -> update_content(content);
        version_map.push_back(active_version);
    }
    else{
        active_version -> update_content(content);
    }
}

void File::snapshot_file(string message){
    if(active_version -> is_snapshot()){
        cout << "It's already a snapshot" << endl;
    }
    else{
        active_version -> create_snapshot(message);
    }
}

//will have to overload this function - rollback_file()
void File::rollback_file(){
    if(active_version -> read_parent() != nullptr)
        active_version = active_version -> read_parent();
}

void File::rollback_file(int version_id){
    if(version_id < 0 || version_id >= total_versions){
        cout << "Incorrect version_id entered. Such version of file does not exist." << endl;
        cout << "Version ID you entered: " << version_id << endl;
        cout << "Total versions there till now: " << total_versions << endl;
    }
    else{
        active_version = version_map[version_id];
    }
}

void File::history_file(){
    while(active_version != nullptr){
        cout << "ID: " << active_version -> read_version_id() << endl;
        //timestamp refers to timestamp of creation
        cout << "Timestamp: " << active_version -> read_timestamp() << endl;
        cout << "Message: " << active_version -> read_message() << endl;
        cout << endl;
        //The file with children would have been snapshotted always
        active_version = active_version -> read_parent();
    }
}

int File::read_tot_versions(){
    return total_versions;
}

time_t File::read_modification_time(){
    return modification_time;
}