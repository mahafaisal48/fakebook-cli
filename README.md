# Fakebook CLI — Console-Based Social Network Simulator

A console-based social network built in C++, modeled loosely on Facebook. Users can register, add friends, send/accept friend requests, create posts, control profile/post visibility, and view a personalized home feed — ranked by recency using a custom heap.

## Features
- **User accounts** — registration with email format validation, gender, age, birthdate, and address
- **Privacy controls** — public/private profiles; individual post visibility toggles
- **Friend system** — send, accept, and remove friend requests
- **Posts** — create and delete posts, timestamped automatically
- **Home feed** — aggregates posts from friends and friends-of-friends (if public), ranked by recency using a max-heap built from post timestamps
- **Profile viewing** — respects privacy rules: locked profiles for non-friends, visibility-filtered posts for public profiles
- **Persistent storage** — all data (users, friends, requests, posts) is saved to and loaded from flat text files
- **Sample data generator** — `fakeDataGenerator.h` seeds the system with realistic dummy users, friendships, posts, and pending requests for testing

## Core Data Structures
- **`DoublyList<T>`** — a custom templated doubly linked list with bidirectional iterator support (used for friends, requests, and posts instead of `std::list`)
- **Custom max-heap** (`heapify_up`/`heapify_down`/`buildHeap`) — builds the home feed by ranking posts by timestamp recency

## Files
| File | Description |
|---|---|
| `main.cpp` | Entry point, menu-driven CLI, file I/O for loading/saving all data |
| `user.h` | `User` class — profile data, friends/requests/posts management, home feed generation |
| `post.h` | `Post` class |
| `address.h` | `address` value class |
| `date.h` | `date` class with calendar validation (leap years, days per month) |
| `DoublyList.h` | Custom doubly linked list container with iterator support |
| `fakeDataGenerator.h` | Generates dummy users, friendships, posts, and pending requests for testing |
| `all_users.txt`, `friends.txt`, `requests.txt` | Sample/seed data files (synthetic, not real user data) |

## Requirements
This project uses `<Windows.h>` for colored console output (`SetConsoleTextAttribute`), so it currently **builds on Windows only**. To run on Linux/macOS, the color-handling code in `main.cpp` would need to be replaced with ANSI escape codes or removed.

On first run with no data files present, it starts empty. Use the built-in data generator to populate sample users, friendships, and posts for testing.
