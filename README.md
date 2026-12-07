# Microblogging CLI

A C++ terminal application with menu-driven sign-up, login, profiles, and short posts. The source also contains flows for following users, searching profiles, liking posts, and replying.

## Versions

| Version | Storage |
| --- | --- |
| [Multi-file](multi-file/main.cpp) | Stores account indexes and activity in local text files and directories. |
| [Single-file](single-file/main.cpp) | Stores its account records in a local `accounts.txt` file. |

## Build and run

Use a C++17 compiler and run from the folder for the version you chose. The commands below initialize the multi-file version's local inputs and open its menu. Run the program in an interactive terminal. Use the arrow keys to navigate and Enter to select.

```bash
cd multi-file
touch accounts.txt emails.txt tweetID.txt deletedID.txt
g++ -std=c++17 main.cpp -o microblog
./microblog
```

For the single-file version, start inside `single-file/` and create only `accounts.txt` before using the same build command. Both versions use the headers in their own `menu/` folder. Use sample account details during local demos.
