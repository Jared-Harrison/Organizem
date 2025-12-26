# Storage Analyzer

A Qt-based desktop application for visualizing and managing disk storage usage with an interactive pie chart interface.

## Features

- **Visual Storage Analysis** - Interactive pie chart showing folder and file sizes
- **Folder Navigation** - Browse through directories with back button support
- **Size Calculation** - Recursive calculation of folder sizes
- **Clean UI** - Split view with chart and file list


## Requirements

- Qt 6.10.0 or higher
- CMake 3.16 or higher
- C++17 compatible compiler

## Design Patterns

This project implements several design patterns:

- **Facade Pattern** - `GUI` class provides a simple interface to complex subsystems
- **Builder Pattern** - `SearchCriteriaBuilder` builds complex objects step by step
- **Separation of Concerns** - Each class has a single, well-defined responsibility

## Usage

1. Launch the application - it starts in your home directory
2. Click on any folder in the list to navigate into it
3. Click "Go Back" to return to the previous folder
4. Click on files to view detailed information
5. The pie chart updates automatically to show current folder contents

## Future Features

Classes are prepared for future implementation:
- **FolderCreator** - Create new folders
- **FileDeleter** - Delete files and folders
- **FileSearcher** - Search for files by name, size, type
- **FileFilter** - Filter and sort file lists

## Future Features
Video explaination link:
https://www.youtube.com/watch?v=N8QbCLIpLPw
