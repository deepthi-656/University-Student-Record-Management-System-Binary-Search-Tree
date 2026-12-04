
# 🌳 University Student Record Management System
## BST vs Hash Table Visualizer

## 🌟 About The Project

The University Student Record Management System is a web-based application that demonstrates how Binary Search Tree (BST) and Hash Table data structures are used to manage student records.

Each student record contains roll number, name, course and marks.

This project implements and compares two important data structures:

- 🌳 Binary Search Tree (BST)
- 🗂️ Hash Table (Separate Chaining)

It provides an interactive visualizer where users can insert, search and delete student records while observing how both data structures work simultaneously.

## 🎯 Project Objectives

- Understand the concept of Binary Search Trees.
- Implement BST insertion, searching and deletion.
- Understand Hash Tables and collision handling.
- Display student records in ascending order of roll numbers.
- Compare BST and Hash Table performance.
- Analyze best, average and worst-case time complexities.

## ⚙️ Technologies Used

- HTML
- CSS
- JavaScript
- C Programming

## ✨ Features

- ➕ Insert student records.
- 🔍 Search student records using roll number.
- 🗑️ Delete student records.
- 🌳 Visualize the Binary Search Tree.
- 🗂️ Visualize Hash Table using chaining.
- 📋 Display student records in ascending order.
- 📊 Compare BST and Hash Table performance.
- ⚡ Run sequential and sample demonstrations.
- 🔄 Rebalance the BST.
- 📈 Display time and space complexity.

## 🧠 Data Structures Used

### 1. Binary Search Tree (BST)

A Binary Search Tree stores student records based on roll numbers.

- Smaller roll numbers are stored on the left.
- Greater roll numbers are stored on the right.
- Inorder traversal displays records in ascending order.

### 2. Hash Table

The Hash Table stores student records using a hash function.

Hash function:

`h(roll number) = roll number % m`

Collision handling is implemented using Separate Chaining.

## 📊 Performance Analysis

The project compares the searching, insertion and deletion operations of BST and Hash Table.

| Operation | BST Average | Hash Table Average |
|---|---|---|
| Search | O(log n) | O(1) |
| Insert | O(log n) | O(1) |
| Delete | O(log n) | O(1) |

## 🚀 How to Run

### Web Visualizer

1. Download or clone this repository.
2. Open the project folder.
3. Open `index.html` in Chrome or Edge.
4. Enter student details.
5. Perform Insert, Search and Delete operations.

### C Visualizer

Compile using:

`gcc bst_visualizer.c -o visualizer`

Run the program:

`./visualizer`

## 📁 Project Files

- `index.html` – Web-based interactive visualizer.
- `bst_visualizer.c` – Complete C implementation of BST and Hash Table.
- `bst.c` – Basic Binary Search Tree implementation.
- `Q1_Report.md` – Problem explanation, comparison and complexity analysis.

## 🏆 Conclusion

This project demonstrates how Binary Search Tree and Hash Table can be used for student record management.

The comparison helps us understand their performance and advantages. BST is recommended, preferably a self-balancing BST, because it supports sorted display and range queries efficiently.
