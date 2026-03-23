# 🎵 MP3 Tag Reader & Editor (C Project)

A command-line based MP3 Tag Reader and Editor written in C that allows users to view and modify ID3v2 metadata of MP3 files.

---

## 📖 Overview

This project provides functionality to:

* 📂 View MP3 metadata (Title, Artist, Album, Year, Genre, Comment)
* ✏️ Edit MP3 metadata fields
* 🛠️ Handle ID3v2 tag structure using file handling in C
* ⚡ Perform efficient byte-level operations

---

## 🚀 Features

* View MP3 tag information
* Edit specific metadata fields
* Command-line interface support
* Error handling for invalid inputs
* Supports ID3v2 tag format

---
## 📸 Outputs

Below are sample outputs demonstrating the functionality of the application:

### 🔍 Viewing MP3 Tags
![Viewing Tags Output](Output_images/img1.png)

### ✏️ Editing MP3 Tags
![Editing Tags Output](Output_images/img2.png)

### ❓ Help Menu
![Help Menu Output](Output_images/img3.png)

---

## 🧠 Concepts Used

* File Handling (`fopen`, `fread`, `fwrite`, `fseek`)
* Command-line argument parsing
* Dynamic memory allocation
* Big-endian to Little-endian conversion
* Understanding MP3 ID3 tag structure

---

## 🗂️ Project Structure

```
├── main.c          # Entry point of the application
├── mp3.h           # Header file with function declarations
├── mp3_view.c      # View MP3 tag details
├── mp3_edit.c      # Edit MP3 tag details
├── mp3_help.c      # Help and usage instructions
├── sample.mp3      # Sample MP3 file (for testing)
```

---

## ⚙️ Compilation & Execution

### 🔧 Compile

```
gcc main.c mp3_view.c mp3_edit.c mp3_help.c -o mp3tag
```

### ▶️ Run

#### View MP3 tags

```
./mp3tag -v sample.mp3
```

#### Edit MP3 tags

```
./mp3tag -e sample.mp3 -t "New Title"
```

---

## 🏷️ Tag Options

| Option | Description |
| ------ | ----------- |
| -t     | Title       |
| -a     | Artist      |
| -A     | Album       |
| -y     | Year        |
| -m     | Genre       |
| -c     | Comment     |

---

## 📸 Example Output

```
========================================
        MP3 Tag Information
========================================

Title      : Example Song
Artist     : Example Artist
Album      : Example Album
Year       : 2025
Genre      : Pop
Comment    : Sample Comment
```

---

## ⚠️ Error Handling

* Displays message when no arguments are provided
* Handles invalid options and missing parameters
* Checks if file is a valid MP3 with ID3 tag

---

## 🛠️ How It Works

* Reads the ID3 header of MP3 files
* Extracts metadata frames (TIT2, TPE1, TALB, etc.)
* Converts byte order for correct data interpretation
* Edits selected fields and safely rewrites the file

---

## 📅 Project Details

* **Author:** Preethi V
* **Duration:** Jan 17, 2026 – Jan 29, 2026

---

## 💡 Future Improvements

* Support for more ID3 frames
* GUI-based application
* Batch processing of multiple files
* Backup before editing

---

## 🤝 Contribution

Feel free to fork this repository and improve the project.

---

## ⭐ Acknowledgment

This project was developed as part of learning system-level programming and file handling in C.
