# 🏥 Hospital Management System (C)

A console-based Hospital Management System built using **C programming**, implementing core **Data Structures** like Linked List and Priority Queue along with **File Handling** for persistent data storage.

---

## 🚀 Features

* ➕ Add new patients
* 🚑 Priority-based patient treatment
* 📋 Display all patient records
* 💾 Persistent storage using files
* 📊 View system statistics
* 🎨 Colored terminal UI for better experience

---

## 🧠 Data Structures Used

### 1. Linked List

* Stores all patient records
* Allows dynamic memory allocation

### 2. Priority Queue (Linked List Implementation)

* Patients are treated based on **severity**
* Higher severity → higher priority

---

## 💾 File Handling

### 📁 `record.txt`

Stores all patient data:

```
ID Name Age BloodGroup Severity
```

### 📁 `data.txt`

Stores system statistics:

```
TotalTreated TotalPatients
```

👉 Ensures data is retained even after program restart.

---

## 🏗️ Structure Design

```c
struct Patient {
    int id;
    char name[50];
    int age;
    char bloodGroup[5];
    int severity;
};
```

---

## ⚙️ How It Works

1. Program loads previous data from files
2. User selects operations from menu
3. Patients are added to:

   * Linked List (records)
   * Priority Queue (treatment order)
4. On treatment:

   * Patient removed from queue
   * Count updated in file
5. Data is saved automatically

---

## 🎯 Severity Levels

| Value | Meaning      |
| ----- | ------------ |
| 1     | Normal       |
| 2     | Serious      |
| 3     | Emergency 🚑 |

---

## 📊 Statistics

The system tracks:

* Total patients registered
* Total patients treated
* Patients currently waiting

---

## 🖥️ Sample Menu

```
1. Add Patient
2. Treat Patient
3. Display Records
4. Exit
5. Show Statistics
```

---

## 🛠️ Technologies Used

* C Programming Language
* Standard Libraries (`stdio.h`, `stdlib.h`, etc.)
* File Handling
* ANSI Escape Codes (for colored output)

---

## ⚠️ Limitations

* No graphical interface (CLI-based)
* Limited input validation
* Data stored in plain text (not secure)

---

## 🚀 Future Improvements

* Add search and delete functionality
* Implement file-based database system
* Add GUI (using C++ / Python)
* Improve priority queue using heap

---

## 🎓 Learning Outcomes

* Understanding of Linked Lists
* Implementation of Priority Queue
* File Handling in C
* Input validation techniques
* Modular programming

---

## 👨‍💻 Author

Developed as a **DSA Mini Project** to demonstrate practical implementation of data structures in real-world scenarios.

---

## 💡 Note

This project demonstrates how **data structures + file handling = real-world application systems**.

---
