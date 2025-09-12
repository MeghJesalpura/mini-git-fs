//this is the main file where I'll be building the functions and stuff
#include "file.hpp"
#include <vector>
#include <iostream>
#include <string>
#include <ctime>
#include <sstream>
using namespace std;
/*
Need to define a hash map here for the different files. Will have to store them lexicographically most probably
*/

template<class S, class T>
//also need three functionalities - insert, find (checks if the key exists or not) and map
class HashMap{
    public:
        struct ll{
            S key;
            T value;
            ll* next;
        };

        ll* arr[10000];
        HashMap(){
            for(int i = 0; i < 10000; i++){
                arr[i] = nullptr;
            }
        }
        void insert(S key, T value){
            int h = hash(key);
            if(arr[h] == nullptr){
                ll* p = new ll();
                p -> key = key;
                p -> value = value;
                p -> next = nullptr;
                arr[h] = p;
            }
            else{
                ll* q = new ll();
                q = arr[h];
                while(q -> next != nullptr){
                    //README.md - if file with same name already exists - printing already exists and no file added
                    if(q -> key == key){
                        cout << "Such file already exists" << endl;
                        return;
                    }
                    q = q -> next;
                }
                ll* p = new ll();
                p -> key = key;
                p -> value = value;
                p -> next = nullptr;
                q -> next = p;
            }
        }

        bool find(S key){
            int h = hash(key);
            if(arr[h] == nullptr)
                return false;
            ll* p = arr[h];
            while(p != nullptr){
                if(p -> key == key)
                    return true;
                p = p -> next;
            }
            return false;
        }

        T operator[](S key){
            int h = hash(key);
            ll* p = arr[h];
            while(p != nullptr){
                if(p -> key == key)
                    return p -> value;
                p = p -> next;
            }
            //by default only checking if the key exists and hence it will return a value while in the loop
            // Not found → insert with default value
            ll* newNode = new ll{key, T(), arr[h]};
            arr[h] = newNode;
            return newNode->value;
        }

        int hash(S key){
            long long int h = 0;
            ostringstream os;
            os << key;
            int m = 1;
            string key1 = os.str();
            for(int i = 0; i < int(key1.size()); i++){
                h += ((int(key1[i]))*m);
                h = h % 10000;
                m *= 17;
            }
            return h;
        }
};

void heapify(vector<pair<long long, string>>& biggest_trees){
    int upper = int(biggest_trees.size()) - 1;
    long long num_left, num_right;
    int k;
    long long num;
    string file_name;
    pair<long long, string> temp_pair;
    for(int j = upper; j >= 0; j--){
        k = j;
        num = biggest_trees[k].first;
        file_name = biggest_trees[k].second;
        while(2*k + 1 <= upper){
            num_left = biggest_trees[2*k + 1].first;
            if(2*k + 2 <= upper){
                num_right = biggest_trees[2*k + 2].first;
                if(num_left > num_right){
                    if(num_left > num){
                        //swap
                        temp_pair = {num, file_name};
                        biggest_trees[k] = biggest_trees[2*k + 1];
                        biggest_trees[2*k + 1] = temp_pair;
                        k = 2*k + 1;
                    }
                    else{
                        break;
                    }
                }
                else{
                    if(num_right > num){
                        //swap
                        temp_pair = {num, file_name};
                        biggest_trees[k] = biggest_trees[2*k + 2];
                        biggest_trees[2*k + 2] = temp_pair;
                        k = 2*k + 2;
                    }
                    else{
                        break;
                    }
                }
            }
            else{
                if(num_left > num){
                    //swap
                    temp_pair = {num, file_name};
                    biggest_trees[k] = biggest_trees[2*k + 1];
                    biggest_trees[2*k + 1] = temp_pair;
                    k = 2*k + 1;
                }
                else{
                    break;
                }
            }
        }
    }
}

void print_k_biggest(int k, vector<pair<long long, string>>& biggest_trees, bool check){
    int upper;
    long long num;
    string file_name;
    long long num_left, num_right;
    pair<long long, string> temp_pair;
    //need to find max for k elements
    for(int j = 0; j < k; j++){
        //swap and trickle down last waala
        if(check == true)
            cout << "File : " << biggest_trees[0].second << " has " << biggest_trees[0].first << " versions." << endl;
        else
            cout << "File : " << biggest_trees[0].second << " has last modification time " << biggest_trees[0].first << endl;
        biggest_trees[0] = biggest_trees[int(biggest_trees.size()) - 1];
        biggest_trees.pop_back();
        upper = int(biggest_trees.size()) - 1;
        if(upper < 0)
            break;
        //now trickle down
        int m = 0;
        num = biggest_trees[m].first;
        file_name = biggest_trees[m].second;
        while(2*m + 1 <= upper){
            num_left = biggest_trees[2*m + 1].first;
            if(2*m + 2 <= upper){
                num_right = biggest_trees[2*m + 2].first;
                if(num_left > num_right){
                    if(num_left > num){
                        //swap
                        temp_pair = {num, file_name};
                        biggest_trees[m] = biggest_trees[2*m + 1];
                        biggest_trees[2*m + 1] = temp_pair;
                        m = 2*m + 1;
                    }
                    else{
                        break;
                    }
                }
                else{
                    if(num_right > num){
                        //swap
                        temp_pair = {num, file_name};
                        biggest_trees[m] = biggest_trees[2*m + 2];
                        biggest_trees[2*m + 2] = temp_pair;
                        m = 2*m + 2;
                    }
                    else{
                        break;
                    }
                }
            }
            else{
                if(num_left > num){
                    //swap
                    temp_pair = {num, file_name};
                    biggest_trees[m] = biggest_trees[2*m + 1];
                    biggest_trees[2*m + 1] = temp_pair;
                    m = 2*m + 1;
                }
                else{
                    break;
                }
            }
        }
    }
}

int main(){
    string s;
    string garbage;
    string command;
    string file_name;
    string content;
    string message;
    string vi;
    int i;
    bool flag;
    int version_id;
    HashMap<string, File*> hash;
    File* ftemp;
    vector<string> l_file_names;
    vector<pair<long long, string>> biggest_trees;//build the heap when asked to print
    vector<pair<time_t, string>> recent_files;
    //also basically need to have that pointer of filename with the location of that file object
    while(true){
        getline(std::cin, s);
        command = "";
        i = 0;
        while(i < int(s.size()) && s[i] != ' '){
            command.push_back(s[i]);
            i = i + 1;
        }
        i = i + 1;
        //README.md - mention about this STOP as well
        if(command == "" || command == "STOP"){
            break;
        }
        else if(command == "RECENT_FILES" || command == "BIGGEST_TREES"){
            //first take the number now
            string num_temp;
            for(int j = i; j < int(s.size()); j++){
                if(int(s[j] - '0') < 0 || int(s[j] - '0') > 9)
                    break;
                num_temp.push_back(s[j]);
            }
            if(num_temp.size() == 0){
                // README.md - mention this in the README file
                cout << "Incorrect format of number entered" << endl;
            }
            else{
                int tot_num = stoi(num_temp);
                string temp_file_name;
                long long temp_file_size;
                time_t temp_mod_time;
                if(command == "BIGGEST_TREES"){
                    biggest_trees.clear();
                    for(int j = 0; j < int(l_file_names.size()); j++){
                        temp_file_name = l_file_names[j];
                        temp_file_size = hash[temp_file_name] -> read_tot_versions();
                        biggest_trees.push_back({temp_file_size, temp_file_name});
                    }
                    //Now heapify and print the tot_num biggest files
                    heapify(biggest_trees);
                    // README.md - mention this too
                    if(tot_num > int(l_file_names.size()))
                        tot_num = int(l_file_names.size());
                    print_k_biggest(tot_num, biggest_trees, true);
                }
                else{
                    recent_files.clear();
                    for(int j = 0; j < int(l_file_names.size()); j++){
                        temp_file_name = l_file_names[j];
                        temp_mod_time = hash[l_file_names[j]] -> read_modification_time();
                        recent_files.push_back({temp_mod_time, temp_file_name});
                    }
                    heapify(recent_files);
                    // README.md - mention this too
                    if(tot_num > int(l_file_names.size()))
                        tot_num = int(l_file_names.size());
                    print_k_biggest(tot_num, recent_files, false);
                }
            }
        }
        else if(command == "CREATE" || command == "READ" || command == "INSERT" || command == "UPDATE" || command == "SNAPSHOT" || command == "ROLLBACK" || command == "HISTORY"){
            file_name = "";
            while(i < int(s.size()) && s[i] != ' '){
                file_name.push_back(s[i]);
                i = i + 1;
            }
            i = i + 1;
            if(command == "CREATE"){
                File* f1 = new File();
                hash.insert(file_name, f1);
                l_file_names.push_back(file_name);
            }
            else if(hash.find(file_name)){
                ftemp = hash[file_name];
                if(command == "READ"){
                    cout << (ftemp -> read_file()) << endl;
                }
                else if(command == "INSERT"){
                    content = "";
                    for(int j = i; j < int(s.size()); j++){
                        content.push_back(s[j]);
                    }
                    ftemp -> insert_file(content);
                }
                else if(command == "UPDATE"){
                    content = "";
                    for(int j = i; j < int(s.size()); j++){
                        content.push_back(s[j]);
                    }
                    ftemp -> update_file(content);
                }
                else if(command == "SNAPSHOT"){
                    message = "";
                    for(int j = i; j < int(s.size()); j++){
                        message.push_back(s[j]);
                    }
                    ftemp -> snapshot_file(message);
                }
                else if(command == "ROLLBACK"){
                    vi = "";
                    flag = false;
                    for(int j = i; j < int(s.size()); j++){
                        if(s[j] - '0' < 0 || s[j] - '0' > 9){
                            cout << "Incorrect format of version id" << endl;
                            flag = true;
                            break;
                        }
                        vi.push_back(s[j]);
                    }
                    // README.md - mention that if version id is incorrect we simply continue with next line then
                    if(flag == true)
                        continue;
                    if(vi.size() == 0){
                        ftemp -> rollback_file();
                        //also mention this in the readme file
                    }
                    else{
                        version_id = stoi(vi);
                        ftemp -> rollback_file(version_id);
                    }
                }
                else if(command == "HISTORY"){
                    ftemp -> history_file();
                }
                else{
                    //mention this in the readme file
                    cout <<  "Incorrect Command" << endl;
                }
            }
            else{
                cout << "No such file exists" << endl;
            }
        }
        else{
            cout << "Incorrect Command" << endl;
            //README.md - mention this
        }
    }
}