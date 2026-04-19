# Simple Linux Guide - Easy & Basic

## PART 1: Installation (5 Easy Steps)

### Step 1: Download VirtualBox
- Go to: https://www.virtualbox.org/
- Click "Download"
- Install it like any program

### Step 2: Download Ubuntu
- Go to: https://ubuntu.com/download/desktop
- Click "Download" (pick the latest version)
- Wait for it to download (~3GB)

### Step 3: Create Virtual Machine
1. Open VirtualBox
2. Click "New"
3. Name: `Ubuntu`
4. Type: `Linux`
5. Version: `Ubuntu 64-bit`
6. Memory: `4096 MB`
7. Storage: `20 GB`
8. Click "Create"

### Step 4: Add Ubuntu File
1. Right-click your VM → "Settings"
2. Click "Storage"
3. Click "Empty" 
4. Click CD icon
5. Choose Ubuntu file
6. Click OK

### Step 5: Install & Run
1. Double-click your VM
2. Choose "Install Ubuntu"
3. Click "Install" (follow simple steps)
4. Wait 15 minutes
5. Restart when done

---

## PART 2: Most Basic Linux Commands

### Navigation (Moving Around)

```bash
pwd                    # Show current folder
ls                     # List files and folders
cd folder_name         # Go into a folder
cd ..                  # Go back one folder
cd ~                   # Go to home folder
cd /                   # Go to root folder
```

---

### Making & Deleting Folders

```bash
mkdir my_folder        # Create new folder
rmdir my_folder        # Delete empty folder
rm -r my_folder        # Delete folder with stuff
```

---

### Files - Create & View

```bash
touch file.txt         # Create empty file
cat file.txt           # View file contents
nano file.txt          # Edit file (press Ctrl+X to save & exit)
```

---

### Files - Copy, Move, Delete

```bash
cp file1.txt file2.txt         # Copy file
mv oldname.txt newname.txt     # Rename/move file
rm file.txt                    # Delete file
```

---

### Finding Files

```bash
find . -name "file.txt"        # Search current folder
locate file.txt                # Search everywhere
grep "word" file.txt           # Find word inside file
```

---

## PART 3: System Information

```bash
whoami                 # Show current user
uname -a               # Show system info
date                   # Show current date/time
df -h                  # Show disk space
free -h                # Show memory usage
top                    # Show running programs (press Q to exit)
```

**Example:**
```bash
whoami
date
df -h
```

---
