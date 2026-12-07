#include <iostream>
#include <string>
#include<algorithm>
#include<fstream>
#include "menu/mmaker.h"
using namespace std;
int CUR_YEAR = 2024;
string ID = "0";
long long int ID_int = 0;
void find_id()
{
    string id = "1";
    fstream file;
    string line;
    file.open("accounts.txt", ios::in);
    if (!file)
        cout << "Error" << endl;
    if (!(file.eof()))
        file >> line;
    while (!(file.eof()))
    {
        if (line == "~tweets:")
        {
            file >> line;
            id = line;
        }
        else
            file >> line;              
    }
    file.close();
    ID = id;
}
int find_likes(string id)
{
    vector<string> likes;
    int flag = 0;
    fstream file;
    string line;
    file.open("accounts.txt", ios::in);
    if (!file)
        cout << "Error" << endl;
    if (!(file.eof()))
        file >> line;
    while (!(file.eof()))
    {
        if (line == "~like:")
        {
            file >> line;
            if (line == id)
            {
                file >> line; // username2 which has liked the tweet.
                for (int i = 0; i < likes.size(); i++)
                {
                    if (line == likes[i])
                    {
                        flag = 1;
                        break;
                    }
                }
                if (flag == 0)
                {
                    likes.push_back(line);
                }
                flag = 0;
            }
        }
        else
            file >> line;              
    }
    file.close();
    return likes.size();
}
class Exit
{
    public:
        Exit(string);
};
class Main_page
{
    public:
        Main_page();
};
class Login;
string remove_space(string line)
{
    string result = "";
    for (int i = 0; i < line.size(); i++)
    {
        if (line[i] == ' ');
        else
            result += line[i];
    }
    return result;
}
bool space(string line)// if there is space returns true
{
    for (int i = 0; i < line.size(); i++) 
    {
        if (line[i] == ' ')
            return true;
    }
    return false;
};
bool check_sex(string sex) // returns false if sexuality is correct.
{
    if (int(sex[0]) == 0)
        return false;
    if (sex == "F" || sex == "f" || sex == "m" || sex == "M")
        return false;
    return true;
};
bool check_date(string date) // returns false if date is correct.
{
    int flag = 0;
    vector<int> d;
    int day, month, year = 0;
    if (int(date[0]) == 0)
        return false;
    if (date[2] == '/' && date[5] == '/')
    {
        for (int i = 0; i < date.size(); i++)
        {
            if (int(date[i]) - 48 <= 9 && int(date[i]) - 48 >= 0)
                d.push_back(int(date[i]) - 48);
            else
                flag ++;
        }
        if (flag == 2)
        {
            day = d[0] * 10 + d[1];
            month = d[2] * 10 + d[3];
            for (int i = 4; i < d.size(); i++)
                year = year * 10 + d[i];
            if (month <= 12 && month > 0)
            {
                // mpnth = 1, 3, 5, 7, 8, 10, 12 => 31 days.
                if (month == 1 || month == 3 || month == 5 || month == 7 || month == 8 || month == 10 || month == 12)
                    if (day > 31 || day <= 0)
                        return true;
                // month = 4, 6, 9, 11 => 30 days.
                if (month == 4 || month == 6 || month == 9 || month == 11)
                    if (day > 30 || day <= 0)
                        return true;
                // month = 2 => 29 days.
                if (month == 2)
                    if (day > 29 || day <= 0)
                        return true;
                if (year > CUR_YEAR || year < 0)
                    return true;
                return false;
            }
            else    
                return true;
        }
        else 
            return true;
    }
    return true;   
};
bool check_username(string username) // returns false if it's unique.
{
    fstream file;
    string line;
    file.open("accounts.txt", ios::in);
    if (!file)
        cout << "Error" << endl;
    while(!(file.eof()))
    {
        file >> line;
        if (line == "~username:")
        {
            file >> line;
            if (line == username)\
            {
                file.close();
                return true;
            }  
        }
    }
    file.close();
    return false;
};
vector<string> following;
void check_following(string username)
{
    following.clear();
    fstream file;
    string line;
    file.open("accounts.txt", ios::in);
    if (!(file.eof()))
        file >> line;
    while (!(file.eof()))
    {
        if (line == "~followings:")
        {
            file >> line;
            if (line == username)
            {
                file >> line;
                following.push_back(line);
            }
        }
        else
            file >> line;
                            
    }
    file.close();
}
bool check_email(string email)
{
    fstream file;
    string line;
    file.open("accounts.txt", ios::in);
    if (!file)
        cout << "Error" << endl;
    while(!(file.eof()))
    {
        file >> line;
        if (line == "~email:")
        {
            file >> line;
            if (line == email)\
            {
                file.close();
                return true;
            }  
        }
    }
    file.close();
    return false;
}
bool valid_email(string email) // if email is valid returns false.
{
    int anum = 0 , dnum = 0;
    if (email.size() == 0)
        return true;
    if (email[0] == '@' || email[email.size() - 1] == '@')
        return true;
    if (email[email.size() - 1] == '.')
        return true;
    for (int i = 0; i < email.size(); i++)
    {
        if (email[i] == '@')
            anum ++;
        if (email[i] == '.')
            dnum ++;
    }
    if (anum == 1 && dnum > 0)
    {
        for (int i = 0; i < email.size(); i++)
        {
            if (email[i] == '@' && email[i + 1] == '.')
                return true;
        }
        return false;
    }
    else
        return true;
}
bool valid_pass(string password) //if pass is valid returms false.
{
    int countnum = 0 , countl = 0 , countu = 0 , counts = 0;
    if (password.size() < 8)
        return true;
    for (int i = 0; i < password.size(); i++)
    {
        if (password[i] >= 48 && password[i] <= 57)
                countnum ++;
        if (password[i] >= 97 && password[i] <= 122)
                countl ++;
        if (password[i] >= 65 && password[i] <= 90)
                countu ++;
        if ((password[i] >= 33 && password[i] <= 47) || (password[i] >= 58 && password[i] <= 64) || 
            (password[i] >= 91 && password[i] <= 96) || (password[i] >= 123 && password[i] <= 126))
                counts ++;
    }
    if (countnum > 0 && countl > 0 && countu > 0 && counts > 0)
            return false;
    else
        return true;
}
bool check_pass(string username, string password) // if password is correct, returns true.
{
    string password2;
    fstream file;
    string line;
    file.open("accounts.txt", ios::in);
    if (!file)
        cout << "Error" << endl;
    while(!(file.eof()))
    {
        file >> line;
        if (line == "~email:")
        {
            file >> line;
            if (line == username)
            {
                file >> line;
                file >> line;
                file >> line;
                file >> line;
                password2 = line;
            }
            else
            { 
                file >> line;
                file >> line;
                if (line == username)
                {
                    file >> line;
                    file >> line;
                    password2 = line;
                }
            }
        }
    }
    file.close();
    if (password2 == password)
        return true;

    return false;
}
bool check_delete(string id) // if deleted returns false.
{
    fstream file;
    string line;
    file.open("accounts.txt", ios::in);
    if (!file)
        cout << "Error" << endl;
    if (!(file.eof()))
        file >> line;
    while (!(file.eof()))
    {
        if (line == "~delete:")
        {
            file >> line;
            if (line == id)
            {
                return false;
            }
        }
        else
            file >> line;
                        
    }
    file.close();
    return true;
}

class Tweet 
{
    private:
        string tweet;
        string id;
        string username; // this tweet is by username.
        string username2;//username2 wants to see this tweet.
        vector<string> like; // these people have liked this tweet.
        int likes = 0;
    public:
        void enter_tweet() 
        {
            menu obj6;
            string dummy = username + " : " + tweet; 
            string dummy2 = to_string(likes) + " LIKES ❤️";
            obj6.menu_head(dummy);
            obj6.add(dummy2, 1, "Like this Tweet.");
            obj6.add("Replies", 2, "show / add replies.");
            obj6.add("Back", 3, "Go Back.");
            if (username2 == username)
                obj6.add("Delete", 4, "Delete this Tweet.");
            getch();
            int w = obj6.display();
            switch (w)
            {
                case 1 :
                {
                    // you can like a tweet multiple times, but it will still count as one.
                    fstream file;
                    file.open("accounts.txt", ios::app);
                    if (!file)
                        cout << "Error" << endl;
                    file << "~like:" << endl;
                    file << id << endl;
                    file << username2 << endl;
                    likes = find_likes(id);
                    enter_tweet();
                    break;
                }
                case 2 :
                {
                    someline5:
                    menu obj7;
                    obj7.menu_head("Replies");
                    obj7.add("Post reply", 1, "add a reply.");
                    obj7.add("Replies", 2, "show all replies to this tweet.");
                    obj7.add("Back", 3, "go back.");
                    getch();
                    int r = obj7.display();
                    switch (r)
                    {
                        case 1 :
                        {
                            cout << "                                                                                                        Post Reply" << endl;
                            cout << "                                                                                                    ******************" << endl << endl;
                            fstream file;
                            string line;
                            string post;
                            file.open("accounts.txt", ios::app);
                            if (!file)
                                cout << "Error" << endl;
                            cout << "Enter your Reply : ";
                            getline(cin, post);
                            find_id();
                            ID_int  = stoi(ID);
                            ID_int++;
                            ID = to_string(ID_int); // adds one to tweet's id.
                            file << "~reply:\n" << id << endl << "~tweets:\n" << ID << endl << username2 << endl << post << endl;
                            file.close();
                            goto someline5;
                            break;
                        }
                        case 2 :
                        {
                            menu obj8;
                            obj8.menu_head("Replies to : " + id);
                            obj8.add("Back", 1, "Go back.");
                            fstream file;
                            string line;
                            file.open("accounts.txt", ios::in);
                            if (!file)
                                cout << "Error" << endl;
                            if (!(file.eof()))
                                file >> line;
                            while (!(file.eof()))
                            {
                                if (line == "~reply:")
                                {
                                    string dummy = "";
                                    file >> line;
                                    if (check_delete(line) && line == id)
                                    {
                                        file >> line >> line;
                                        if (check_delete(line))
                                        {
                                            int id_num = stoi(line);
                                            file >> line >> line;
                                            while (line != "~username:" && !(file.eof()) && line != "~tweets:" && line != "~followers:" && line != "~followings:" 
                                            && line != "~like:" && line != "~delete:" && line != "~date:" && line != "~sex:" && line != "~email:" && line != "~reply:")
                                            {
                                                dummy = dummy + line + " ";
                                                file >> line;
                                            }
                                            obj8.add(dummy, id_num, "open this reply.");
                                        }
                                    }
                                }
                                else 
                                    file >> line;
                            }
                            file.close();
                            getch();
                            int k = obj8.display();
                            switch(k)
                            {
                                case 1 :
                                {
                                    break;
                                }
                                default : 
                                {
                                    fstream file;
                                    string line;
                                    string username_dummy;
                                    file.open("accounts.txt", ios::in);
                                    if (!file)
                                        cout << "Error" << endl;
                                    if (!(file.eof()))
                                    file >> line;
                                    while (!(file.eof()))
                                    {
                                        if (line == "~tweets:")
                                        {
                                            file >> line;
                                            if (line == to_string(k))
                                            {
                                                file >> line;
                                                username_dummy = line;
                                            }
                                        }
                                        else
                                            file >> line;
                                    }
                                    file.close();
                                    Tweet tweetttt(username_dummy, username2, to_string(k));
                                    enter_tweet();
                                    break;
                                }
                            }
                            goto someline5;
                            break;

                        }
                        case 3 :
                        {
                            break;
                        }
                    }
                    break;
                }
                case 3 :
                {
                    break;
                }
                case 4 :
                {
                    fstream file;
                    file.open("accounts.txt", ios::app);
                    if (!file)
                        cout << "Error" << endl;
                    file << "~delete:" << endl; 
                    file << id << endl;
                    break;
                }
            }
            
        }
        Tweet(string username, string username2, string id) // username2 has opened a tweet by username
        {
            this -> username = username;
            this -> username2 = username2;
            this -> id = id;
            fstream file;
            string line;
            file.open("accounts.txt", ios::in);
            if (!file)
                cout << "Error" << endl;
            if (!(file.eof()))
                file >> line;
            while (!(file.eof()))
            {
                if (line == "~tweets:")
                {
                    file >> line;
                    if (line == id)
                    {
                        file >> line;
                        file >> line;
                        while (line != "~username:" && !(file.eof()) && line != "~tweets:" && line != "~followers:" && line != "~followings:" 
                            && line != "~like:" && line != "~delete:" && line != "~date:" && line != "~sex:" && line != "~email:")
                        {
                            tweet = tweet + line + " ";
                            file >> line;
                        }
                    }
                }
                else    file >> line;
            }
            file.close();
            likes = find_likes(id);
            enter_tweet();
        }
};

class Profile
{
    private:
        string username;
        string username2;
        string name;
        string lname;
        string date;
        string sex;
    public:
        void enter_profile()
        {
            menu obj4;
            obj4.menu_head(username);
            obj4.add("Profile", 1, "Display Profile.");
            obj4.add("Tweets", 2, "Display Tweets.");
            obj4.add("Followers / Followings", 3, "Display Followers and Followings.");
            obj4.add("FOLLOW", 4, "To follow user.");
            obj4.add("Back", 5, "Go to Home Page.");
            getch();
            int t = obj4.display();
            switch (t)
            {
                case 1 :
                {
                    fstream file;
                    string line;
                    file.open("accounts.txt", ios::in);
                    if (!file)
                        cout << "Error" << endl;
                    if (!(file.eof()))
                        file >> line;
                    while (!(file.eof()))
                    {
                        if (line == "~username:")
                        {
                            file >> line;
                            if (line == username)
                            {
                                file >> line >> line; //reads password from file.
                                file >> line >> line; //reads name from file.
                                name = line;
                                file >> line >> line; //reads lname from file;
                                lname = line;
                                file >> line >> line; //reads date from file.
                                date = line;
                                file >> line >> line; //reads sex from line.
                                sex = line;
                            }
                            file >> line;
                        }
                        else
                            file >> line;
                    }
                    file.close();
                    cout << "Username : " << username << endl;
                    cout << "Name : " << name << endl;
                    cout << "Last Name : " << lname << endl;
                    if (date == "~")
                        cout << "Date of birth : " << endl;
                    else
                        cout << "Date of birth : " << date << endl;
                    if (sex == "~")
                        cout << "Sexuality : " << endl;
                    else
                        cout << "Sexuality : " << sex << endl;
                    enter_profile();
                    break;
                }
                case 2 :
                {
                    some_line2:
                    menu tweets;
                    tweets.menu_head("Tweets");
                    int flag = 0;
                    fstream file;
                    string line;
                    file.open("accounts.txt", ios::in);
                    if (!file)
                        cout << "Error" << endl;
                    if (!(file.eof()))
                        file >> line;
                    while (!(file.eof()))
                    {
                        if (line == "~tweets:")
                        {
                            string dummy = "";
                            file >> line;
                            if (check_delete(line))
                            {
                                string id = line;
                                int id_num = stoi(line);
                                file >> line;
                                string username_dummy = line;
                                if (line == username)
                                    flag = 1;
                                if (flag == 1)
                                {
                                    file >> line;
                                    while (line != "~username:" && !(file.eof()) && line != "~tweets:" && line != "~followers:" && line != "~followings:" 
                                        && line != "~like:" && line != "~delete:" && line != "~date:" && line != "~sex:" && line != "~email:" && line != "~reply:")
                                    {
                                        dummy = dummy + line + " ";
                                        file >> line;
                                    }
                                    flag = 0;
                                    tweets.add(dummy, id_num , username_dummy);
                                }
                            }
                        }
                        else
                            file >> line;
                        
                    }
                    file.close();
                    tweets.add("Back", 1, "Go back.");
                    getch();
                    int e = tweets.display();
                    switch(e)
                    {
                        case 1 :
                        {
                            break;
                        }
                        default : 
                        {
                            fstream file;
                            string line;
                            string username_dummy;
                            file.open("accounts.txt", ios::in);
                            if (!file)
                                cout << "Error" << endl;
                            if (!(file.eof()))
                            file >> line;
                            while (!(file.eof()))
                            {
                                if (line == "~tweets:")
                                {
                                    file >> line;
                                    if (line == to_string(e))
                                    {
                                        file >> line;
                                        username_dummy = line;
                                    }
                                }
                                else
                                    file >> line;
                            }
                            file.close();
                            Tweet tweetttt(username_dummy, username2, to_string(e));
                            goto some_line2;
                            break;
                        }
                    }
                    enter_profile();
                    break;
                }
                case 3 :
                {
                    fstream file;
                    string line;
                    file.open("accounts.txt", ios::in);
                    if (!file)
                        cout << "Error" << endl;
                    if (!(file.eof()))
                        file >> line;
                    cout << "Followers : " << endl;
                        while (!(file.eof()))
                        {
                            if (line == "~followers:")
                            {
                                file >> line;
                                if (line == username)
                                {
                                    file >> line;
                                    cout << line << endl;   
                                }
                            }
                            else
                                file >> line;
                            
                        }
                    file.close();
                    file.open("accounts.txt", ios::in);
                    if (!(file.eof()))
                        file >> line;
                    cout << "Followings : " << endl;
                        while (!(file.eof()))
                        {
                            if (line == "~followings:")
                            {
                                file >> line;
                                if (line == username)
                                {
                                    file >> line;
                                    cout << line << endl;
                                }
                            }
                            else
                                file >> line;
                            
                        }
                    file.close();
                    enter_profile();
                    break;
                }
                case 4 :
                {
                    int flag = 0;
                    if (username == username2)
                    {
                        cout << "you can't follow yourself." << endl;
                        enter_profile();
                        break;
                    }
                    fstream file;
                    string line;
                    file.open("accounts.txt", ios::in);
                    if (!file)
                        cout << "Error" << endl;
                    if (!(file.eof()))
                        file >> line;
                    while (!(file.eof()))
                    {
                        if (line == "~followings:")
                        {
                            file >> line;
                            if (line == username2)
                            {
                                file >> line;
                                if (line == username)
                                {
                                    cout << "you already follow " << username << endl;
                                    flag = 1;
                                    break;
                                }
                                
                            }
                        }
                        file >> line;
                    }
                    file.close();
                    file.open("accounts.txt", ios::app);
                    if (flag == 0)
                    {
                        file << "~followers:" << endl;
                        file << username << endl;
                        file << username2 << endl;
                        file << "~followings:" << endl;
                        file << username2 << endl;
                        file << username << endl;
                        file.close();
                    }
                    file.close();
                    enter_profile();
                    break;
                }
                case 5 : 
                {
                    break;
                }
            }
        }
        Profile(string username , string username2) // username2 searchs for username.
        {
            this -> username = username;
            this -> username2 = username2;
            enter_profile();
        }

};

void create_account(string name, string lname, string username, string email, string password, string date, string sex)
{
    fstream file;
    file.open("accounts.txt", ios::app);
    if (!file)
        cout << "Error" << endl;
    file << "~email:\n" << email << endl;
    file << "~username:\n" << username << endl;
    file << "~password:\n" << password << endl;
    file << "~name:\n" << name << endl;
    file << "~lname:\n" << lname << endl;
    file << "~date:\n" << date << endl;
    file << "~sex:\n" << sex << endl;
    file.close();
}

class Signup
{
    private:
        string name;
        string lname;
        string username;
        string password;
        string password2;
        string email;
        string date;
        string sex;
    public:
        Signup()
        {
            cout << "\n\n";
            cout << "Name : ";
            getline(cin, name);
            while (space(name) || name.size() == 0)
            {
                cout << "Enter name without space !" << endl;
                cout << "Name : ";
                getline(cin, name);
            }
            cout << "Last Name : ";
            getline(cin, lname);
            while (space(lname) || lname.size() == 0)
            {
                cout << "Enter last name without space !" << endl;
                cout << "Last Name : ";
                getline(cin, lname);
            }
            cout << "Username : ";
            getline(cin, username);
            while (check_username(username) || space(username) || username.size() == 0)
            {
                cout << "please enter a different username." << endl;
                cout << "Username : ";
                getline(cin, username);
            }
            cout << "Email : ";
            getline(cin, email);
            while (check_email(email) || valid_email(email) || space(email))
            {
                cout << "please enter a different / valid emial." << endl;
                cout << "Email : ";
                getline(cin, email);
            }
            cout << "Password : ";
            getline(cin, password);
            while(valid_pass(password) || space(password) || password.size() == 0)
            {
                cout << "please enter a valid password." << endl;
                cout << "Password : ";
                getline(cin, password);
            }
            cout << "Repeat your Password : ";
            getline(cin, password2);
            while (password2 != password)
            {
                cout << "Password doesn't match." << endl;
                cout << "Password : ";
                getline(cin, password);
                while(valid_pass(password) || space(password) || password.size() == 0)
                {
                    cout << "please enter a valid password." << endl;
                    cout << "Password : ";
                    getline(cin, password);
                }
                cout << "Repeat your Password : ";
                getline(cin, password2);
            }
            cout << "Birth Date (Day / Month / Year): ";
            getline(cin, date);
            date = remove_space(date);
            while (check_date(date))
            {
                cout << "We don't accept alien dates, try again." << endl;
                cout << "Birth Date (Day / Month / Year): ";
                getline(cin, date);
                date = remove_space(date);   
            }
            if (date.size() == 0)
                date = "~";
            cout << "Sexuality (F / M) : ";
            getline(cin, sex);
            sex = remove_space(sex);
            while (check_sex(sex))
            {
                cout << "try again." << endl;
                cout << "Sexuality (F / M) : ";
                getline(cin, sex);
                sex = remove_space(sex); 
            }
            if (sex.size() == 0)
                sex = "~";
            create_account(name, lname, username, email, password, date, sex);
            Main_page main_page4;
        }
};

class Login
{
    private:
        string username;
        string password;
        string name;
        string lname;
        string sex;
        string date;
        string email;    
    public:
        void enter()
        {
            vector<string> tweets_v;
            menu obj2;
            obj2.menu_head("Home Page");
            obj2.add("Tweets", 1, "All the Tweets.");
            obj2.add("Settings", 2, "For exit.");
            obj2.add("Post", 3, "Post a Tweet.");
            obj2.add("My Profile", 4, "Personal information.");
            obj2.add("Search", 5, "Search");
            getch();
            int y = obj2.display();
            switch (y)
            {
                case 1 :
                {
                    some_line:
                    menu tweets;
                    tweets.menu_head("Tweets");
                    int flag = 0;
                    fstream file;
                    string line;
                    file.open("accounts.txt", ios::in);
                    if (!file)
                        cout << "Error" << endl;
                    if (!(file.eof()))
                        file >> line;
                    while (!(file.eof()))
                    {
                        if (line == "~tweets:")
                        {
                            string dummy = "";
                            file >> line;
                            if (check_delete(line))
                            {
                                string id = line;
                                int id_num = stoi(line);
                                file >> line;
                                string username_dummy = line;
                                check_following(username);
                                for (int i = 0; i < following.size(); i++) 
                                {
                                    if (line == following[i])
                                        flag = 1;
                                }
                                if (flag == 1)
                                {
                                    file >> line;
                                    while (line != "~username:" && !(file.eof()) && line != "~tweets:" && line != "~followers:" && line != "~followings:" 
                                        && line != "~like:" && line != "~delete:" && line != "~date:" && line != "~sex:" && line != "~email:" && line != "~reply:")
                                    {
                                        dummy = dummy + line + " ";
                                        file >> line;
                                    }
                                    flag = 0;
                                    tweets.add(dummy, id_num , username_dummy);
                                }
                            }
                        }
                        else
                            file >> line;
                        
                    }
                    file.close();
                    tweets.add("Back", 1, "Go back.");
                    getch();
                    int e = tweets.display();
                    switch(e)
                    {
                        case 1 :
                        {
                            break;
                        }
                        default : 
                        {
                            fstream file;
                            string line;
                            string username_dummy;
                            file.open("accounts.txt", ios::in);
                            if (!file)
                                cout << "Error" << endl;
                            if (!(file.eof()))
                            file >> line;
                            while (!(file.eof()))
                            {
                                if (line == "~tweets:")
                                {
                                    file >> line;
                                    if (line == to_string(e))
                                    {
                                        file >> line;
                                        username_dummy = line;
                                    }
                                }
                                else
                                    file >> line;
                            }
                            file.close();
                            Tweet tweetttt(username_dummy, username, to_string(e));
                            goto some_line;
                            break;
                        }
                    }
                    enter();
                    break;
                }
                case 2 :
                {
                    menu setting;
                    setting.menu_head("Settings");
                    setting.add("Edit", 1, "For Editting.");
                    setting.add("Exit", 2, "For Exit.");
                    getch();
                    int settt = setting.display();
                    string name2 = name;
                    string lname2 = lname;
                    string date2 = date;
                    string sex2 = sex;
                    string password2 = password;
                    switch (settt)
                    {
                        case 1 :
                        {
                            someline3:
                            menu edit;
                            edit.menu_head("Edit");
                            edit.add("Back", 1, "Go Back");
                            edit.add("Name", 2, "Change Name");
                            edit.add("Last Name", 3, "Change Last Name");
                            edit.add("Date", 4, "Change Date");
                            edit.add("Sexuality", 5, "Change Sexuality");
                            edit.add("Password", 6, "Change Password");
                            edit.add("Enter", 7, "To Finalize The Changes.");
                            getch();
                            int edittt = edit.display();
                            switch (edittt)
                            {
                                case 1 :
                                {
                                    enter();
                                    break;
                                }
                                case 2 :
                                {
                                    cout << "New Name : ";
                                    getline(cin, name2);
                                    while (space(name2) || name2.size() == 0)
                                    {
                                        cout << "Enter new name without space !" << endl;
                                        cout << "New Name : ";
                                        getline(cin, name2);
                                    }
                                    goto someline3;
                                    break;
                                }
                                case 3 :
                                {
                                    cout << "New Last Name : ";
                                    getline(cin, lname2);
                                    while (space(lname2) || lname2.size() == 0)
                                    {
                                        cout << "Enter new last name without space !" << endl;
                                        cout << "New Last Name : ";
                                        getline(cin, lname2);
                                    }
                                    goto someline3;
                                    break;
                                }
                                case 4 :
                                {
                                    cout << "New Birth Date (Day / Month / Year): ";
                                    getline(cin, date2);
                                    date2 = remove_space(date2);
                                    while (check_date(date2))
                                    {
                                        cout << "We don't accept alien dates, try again." << endl;
                                        cout << "New Birth Date (Day / Month / Year): ";
                                        getline(cin, date2);
                                        date2 = remove_space(date2);   
                                    }
                                    if (date2.size() == 0)
                                        date2 = "~";
                                    goto someline3;
                                    break;
                                }
                                 case 5 :
                                {
                                    cout << "New Sexuality (F / M) : ";
                                    getline(cin, sex2);
                                    sex2 = remove_space(sex2);
                                    while (check_sex(sex2))
                                    {
                                        cout << "try again." << endl;
                                        cout << "New Sexuality (F / M) : ";
                                        getline(cin, sex2);
                                        sex2 = remove_space(sex2); 
                                    }
                                    if (sex2.size() == 0)
                                        sex = "~";
                                    goto someline3;
                                    break;
                                }
                                case 6 :
                                {
                                    cout << "New Password : ";
                                    getline(cin, password2);
                                    while(valid_pass(password2) || space(password2) || password2.size() == 0)
                                    {
                                        cout << "please enter a valid password." << endl;
                                        cout << "New Password : ";
                                        getline(cin, password2);
                                    }
                                    goto someline3;
                                    break;
                                }
                                case 7 :
                                {
                                    name = name2;
                                    lname = lname2;
                                    date = date2;
                                    password = password2;
                                    sex = sex2;
                                    create_account(name2, lname2, username, email, password2, date2, sex2);
                                    enter();
                                    break;
                                }
                            }
                            break;
                        }
                        case 2 :
                        {
                            Exit exit(username);
                            break;
                        }
                    }
                    break;
                }
                case 3 :
                {
                    cout << "                                                                                                        Post" << endl;
                    cout << "                                                                                                    ************" << endl << endl;
                    fstream file;
                    string line;
                    string post;
                    file.open("accounts.txt", ios::app);
                    if (!file)
                        cout << "Error" << endl;
                    cout << "Enter your Tweet : ";
                    getline(cin, post);
                    find_id();
                    ID_int  = stoi(ID);
                    ID_int++;
                    ID = to_string(ID_int); // adds one to tweet's id.
                    file << "~tweets:\n" << ID << endl << username << endl << post << endl;
                    file.close();
                    enter();
                    break;
                }
                case 4 :
                {
                    Profile profile(username, username);
                    enter();
                    break;
                }
                case 5 : 
                {
                    vector<string> search1; // has all the acounts with such name or last name or username.
                    vector<string> search2; // has all the acounts with such username.
                    vector<int> search_delete; // for tweet ids.
                    string username_s;
                    string username_dummy;
                    string name_dummy;
                    string lname_dummy;
                    string username_tweet;
                    string id_dummy = "0";
                    int flag = 0;
                    int check = 0;
                    cout << "Search :   ";
                    getline(cin, username_s);
                    fstream file;
                    string line;
                    file.open("accounts.txt", ios::in);
                    if (!file)
                        cout << "Error" << endl;
                    while(!(file.eof()))
                    {
                        file >> line;
                        if (line == "~username:")
                        {
                            file >> line;
                            username_dummy = line;
                            file >> line >> line >> line >> line;
                            name_dummy = line;
                            file >> line >> line;
                            lname_dummy = line;
                            if (username_s == name_dummy || username_s == lname_dummy)
                                search1.push_back(username_dummy);
                            else if (username_s == username_dummy)
                            {
                                int flag = 0;
                                for (int i = 0; i < search2.size(); i++)
                                {
                                    if (username_dummy == search2[i])
                                    flag = 1;
                                }
                                if (flag == 0)
                                    search2.push_back(username_dummy);
                            }    
                            else
                            {
                                for (int i = 0; i < search1.size(); i++)
                                {
                                    if (username_dummy == search1[i] )
                                        search1.erase(search1.begin() + i); 
                                }
                            }
                        }
                        else if (line == "~tweets:")
                        {
                            file >> line;
                            if (username_s == line)
                                id_dummy = line;
                            file >> line;
                            username_tweet = line;
                        }
                        else if (line == "~delete:")
                        {
                            file >> line;
                            if (username_s == line)
                                id_dummy = "0";
                        }
                    }
                    for (int i = 0; i < search2.size(); i++)
                    {
                        int flagg = 0;
                        for (int j = 0; j < search1.size(); j++)
                        {
                            if (search2[i] == search1[j])
                                flagg = 1;
                        }
                        if (flagg == 0)
                            search1.push_back(search2[i]);
                    }
                    someline4:
                    menu searched;
                    searched.menu_head(username_s);
                    searched.add("Back", 1, "Go back") ;
                    if (id_dummy != "0")
                        searched.add(id_dummy, 2, "open tweet with tweet-ID.");
                    for (int i = 0; i < search1.size(); i++)
                    {
                        searched.add(search1[i], i + 3, "open this profile.");
                    }
                    getch();
                    int l = searched.display();
                    switch (l)
                    {
                        case 1 :
                        {
                            enter();
                            break;
                        }
                        case 2 :
                        {
                            Tweet tweet(username_tweet, username, id_dummy);
                            enter();
                            break;
                        }
                        default :
                        {
                            Profile profile(search1[l - 3], username);
                            goto someline4;
                            break;
                        }

                    }
                    file.close();
                    break;
                }
            }

        }
        void set(string username)
        {
            fstream file;
            string line;
            file.open("accounts.txt", ios::in);
            if (!file)
                cout << "Error" << endl;
            while(!(file.eof()))
            {
                file >> line;
                if (line == "~email:")
                {
                    file >> line;
                    if (line == username)
                    {
                        this -> email = line;
                        file >> line;
                        file >> line;
                        this -> username = line;
                        file >> line >> line;
                        this -> password = line;
                        file >> line >> line;
                        this -> name = line;
                        file >> line >> line;
                        this -> lname = line;
                        file >> line >> line;
                        this -> date = line;
                        file >> line >> line;
                        this -> sex = line;
                    }
                    else
                    { 
                        file >> line;
                        file >> line;
                        if (line == username)
                        {
                            this -> username = line;
                            file >> line >> line;
                            this -> password = line;
                            file >> line >> line;
                            this -> name = line;
                            file >> line >> line;
                            this -> lname = line;
                            file >> line >> line;
                            this -> date = line;
                            file >> line >> line;
                            this -> sex = line;
                        }
                    }
                }
            }
        }
        Login()
        {
            cout << "Username or Email : ";
            getline(cin, username);
            while (!(check_username(username)) && !(check_email(username)))
            {
                cout << "please enter a valid username or email." << endl;
                cout << "Username or Email : ";
                getline(cin, username);
            }
            cout << "Password : ";
            getline(cin, password);
            while (!(check_pass(username, password)))
            {
                cout << "please enter the correct password." << endl;
                cout << "Password : ";
                getline(cin, password);
            }
            set(username);
            enter();
        }
        Login(string username)
        {
            set(username);   
        }
        friend class Exit;
};

Main_page::Main_page()
{
    menu obj;
    obj.menu_head("Microblogging CLI");
    obj.add("Login", 1, "I already have an account.");
    obj.add("Signup", 2, "I want to make an account.");
    obj.add("Exit", 3, "I want to Exit.");
    getch();
    int x = obj.display();
        switch (x)
        {
            case 1 :
            {
                cout << "                                                                                                       Login" << endl;
                cout<< "                                                                                                  ***************" << endl << endl;
                Login login;
                break;
            }
            case 2 :
            {
                cout << "                                                                                                       Signup" << endl;
                cout << "                                                                                                 ******************" << endl << endl;
                Signup signup;
                break;
            }
            case 3 :
                Exit exit("main_page");
                break;
        }
};

Exit::Exit(string command)
{
    if (command == "main_page")
    {
        menu obj3;
        obj3.add("Yes", 1, "Are you sure you want to exit ?");
        obj3.add("No", 2, "Are you sure you want to exit ?");
        int z = obj3.display();
        switch (z)
        {
            case 1 :
            {
                break;
            }
            case 2 :
            {
                Main_page main_page2;
                break;
            }
        }
    }
    else
    {
        menu obj3;
        obj3.menu_head("Exit");
        obj3.add("Yes", 1, "Are you sure you want to exit ?");
        obj3.add("No", 2, "Are you sure you want to exit ?");
        int z = obj3.display();
        switch (z)
        {
            case 1 :
            {
                Main_page main_page3;
                break;
            }
            case 2 :
            {
                Login login(command);
                login.enter();
                break;
            }
        }
    }
};

int main()
{
    Main_page main_page;
}
