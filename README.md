# Red-Black Tree Dictionary

This project implements a **dictionary** using a **Red-Black Tree** data structure in C.  
It allows loading words from a dictionary file, searching for words, inserting new words, and displaying tree statistics such as size and height.

---

## 📂 Project Structure
```

├── main.c                  # Source code
├── EN-US-Dictionary.txt    # Dictionary word list (one word per line)
└── README.md               # Project documentation

````

---

## ⚙️ Features
- Load dictionary words into a **Red-Black Tree**.
- Perform an **in-order traversal** to print words alphabetically.
- **Search** for a word in the dictionary.
- **Insert** new words while maintaining Red-Black Tree properties.
- Display the **height** and **size** of the tree.
- Menu-driven interface for user interaction.

---

## 📘 How It Works
1. **Load Dictionary**  
   The program reads words from `EN-US-Dictionary.txt` and inserts them into the Red-Black Tree.

2. **Menu Options**
   - Print dictionary words in order.
   - Search for a word.
   - Insert a new word manually.
   - Display tree height.
   - Display tree size.
   - Exit.

---

## ▶️ Compilation & Execution
Use `gcc` to compile and run:

```bash
gcc main.c -o dictionary
./dictionary
````

---

## 📝 Example `EN-US-Dictionary.txt`

```
apple
banana
cherry
date
elderberry
```

---

## 🖥️ Sample Run

```
Choose what you want to do:
1--> Print the dictionary in order.
2--> Search for a word in the dictionary.
3--> Insert a new word into the dictionary.
4--> Height of the tree.
5--> Size of the tree.
6--> Close.
```

---

## 📊 Tree Properties

* **Balanced** insertion is maintained using **Red-Black Tree rotations and recoloring**.
* Ensures efficient **search**, **insert**, and **traversal** operations.

---

## 📌 Notes

* The program expects a file named **EN-US-Dictionary.txt** in the project directory.
* Words are compared case-insensitively (`strcasecmp` is used).
* The tree root is always black, maintaining Red-Black Tree properties.

---

> README.md is generated using ChatGPT
