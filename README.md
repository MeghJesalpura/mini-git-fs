# My COL106 Long Assignment 1 - Megh Bhavesh Jesalpura

## Description
This project implements a student management system in C++ using Trees, HashMaps and Heaps.

## Requirements
- g++
- Linux/MacOS terminal or Command Prompt Windows

## How to Compile/Build the script
Run the build script : 
In windows command prompt write - "build.bat"
In Linux/MacOS terminal write - "dos2unix build.sh", follow up with "chmod +x build.sh", follow up with "./build.sh"


## After compilation run
- How to run the code: 
In windows command prompt write - "myprogram.exe"
In Linux/MacOS terminal write - "myprogram.exe"

- How to input different commands:
Just enter the different commands in the terminal/command prompt like "CREATE f1", "READ f1", etc,.
Note that the command need to be all CAPs and every string entered is case sensitive

## Handling of incorrect / inconsistent inputs
- Incorrect Command name is entered - prints "Incorrect Command"

- Incorrect File name or trying to modify/insert/other_command on a file which does not exist - prints "No such file exists"

- Incorrect versionID is entered
    If incorrect format(not a number) - prints "Incorrect format of version id"                             
    If incorrect number(such a version number of the file does not exist) - prints the following:
        "Incorrect version_id entered. Such version of file does not exist."
        "Version ID you entered: " version_id 
        "Total versions there till now: " total_versions
    If an empty version ID is mentioned in rollback - The active version of the file rollbacks to it's parent(if and only if parent 
    is not a nullptr). If parent is a nullptr here than stays as it is.

- Duplicated Creation or if a filename which has already been used is used again to create a file again - prints the following:
    "Such file already exists"

- Duplicated Snapshotting or trying to snapshot a file which has already been snapshotted - prints the following:
    "It's already a snapshot"

- Stopping the execution - The execution of the program can be stopped by writing "STOP" as the command

- Printing [num] biggest files or [num] most recent files
    If [num] is not an integer(string having other characters), prints "Incorrect format of number entered"
    If [num] is more than total number of files till now, prints all the files till now in the required order

- Also if no content or no message is mentioned while Inserting, Updating or Snapshotting, empty string "" is taken as the content or the message respectively.

## File structure
- main.cpp - contains the I/O and creation and management of file objects. It also has the class HashMap(handles the hashing of file names to their pointers using the concept of unordered map and the base 17). Also has the operations to heapify and print System-wide analytics - RECENT_FILES [num], BIGGEST_TREES [num]
- file.cpp - contains the Tree for the different versions and the Hashmap that links the Unique ID to the pointers of the tree nodes
- file.hpp - header file for file.cpp
- treenode.cpp - contains the node of the tree which contains all the detail about that specific version
- treenode.hpp - header file for treenode.cpp
- build.sh - file to be used to build the exe file in MacOS/Linux
- build.bat - file to be used to build the exe file in Windows
- myprogram_megh.exe - this is the executable file as created by me while compiling and checking. When you build it, you need to run myprogram.exe and not myprogram_megh.exe

## Author
- Name - Megh Bhavesh Jesalpura
- Entry number - 2024CS10844

