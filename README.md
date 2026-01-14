# Playlist Manager in C
This repository contains a simple Playlist Manager implemented in C using a **circular linked list**.
Users can manage songs in a playlist through a **menu-driven interface**.

---

## Features
- Add a new song to the playlist  
- Delete a song by its title  
- Print the playlist in order  
- Reverse the playlist  
- Count the total number of songs  
- Free all allocated memory on exit

Since the playlist is implemented as a circular linked list, the last song points back to the first.

---

## Skills Demonstrated
- Dynamic memory management (malloc, free)
- Pointers and structures
- Linked list operations (insertion, deletion, traversal)
- String handling (strcpy, strcmp)
- User input handling in menu-based interaction
- Edge case handling

---

## How to Run
1. Compile the C file:
```bash
gcc playlist_manager.c -o playlist_manager
```

2. Run the program:
```bash
./playlist_manager
```

3. After running the program, you will see the following menu:
```markdown
***** PLAYLIST MANAGER *****
1. Add song
2. Delete song
3. Print playlist
4. Reverse playlist
5. Count songs
6. Exit
```

4. Enter the number corresponding to the desired action.

> Note: Song titles must be single words (no spaces).
