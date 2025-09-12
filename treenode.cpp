//file.cpp - need to implement the tree
#include <vector>
#include <string>
#include <ctime>
#include "treenode.hpp"
using namespace std;

/*
int version_id;
string content;
string message;
time_t created_timestamp;
time_t snapshot_timestamp;
TreeNode* parent;
vector<TreeNode*> children;
*/

TreeNode::TreeNode(){
    version_id = 0;
    content = "";
    message = "";
    created_timestamp = std::time(nullptr);
    snapshot_timestamp = (-1)*(std::time(nullptr));
    parent = nullptr;
}

int TreeNode::read_version_id(){
    return version_id;
}

void TreeNode::set_version_id(int version_id){
    this -> version_id = version_id;
}

string TreeNode::read_content(){
    return content;
}

bool TreeNode::is_snapshot(){
    if(snapshot_timestamp > 0){
        return true;
    }
    else{
        return false;
    }
}

time_t TreeNode::read_timestamp(){
    return (created_timestamp);
}

void TreeNode::add_content(string new_content){
    content.append(new_content);
}

void TreeNode::update_content(string content){
    this -> content = content;
}

void TreeNode::create_snapshot(string message){
    snapshot_timestamp = std::time(nullptr);
    this -> message = message;
}

string TreeNode::read_message(){
    return message;
}

TreeNode* TreeNode::read_parent(){
    return parent;
}

void TreeNode::set_parent(TreeNode* parent){
    this -> parent = parent;
}

void TreeNode::add_child(TreeNode* child){
    children.push_back(child);
}