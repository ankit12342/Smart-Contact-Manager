
#include <bits/stdc++.h>
using namespace std;

struct Contact
{
    string name;
    string phone;
    string email;
};

struct TrieNode
{
    unordered_map<char, TrieNode *> children;
    vector<Contact *> Contacts;
};

class Trie
{
private:
    TrieNode *root;

public:
    Trie()
    {
        root = new TrieNode();
    }

    void insert(const string &name, Contact *contact)
    {
        TrieNode *node = root;

        for (char ch : name)
        {
            ch = tolower(ch);
            if (!node->children[ch])
                node->children[ch] = new TrieNode();

            node = node->children[ch];
            node->Contacts.push_back(contact);
        }
    }

    vector<Contact *> searchPrefix(const string &prefix)
    {
        TrieNode *node = root;

        for (char ch : prefix)
        {
            ch = tolower(ch);

            // agar path hi nahi hai, matlab koi match nahi
            if (!node->children.count(ch))
                return {};

            node = node->children[ch];
        }

        // yahan tak aaye matlab prefix mil gaya
        return node->Contacts;
    }
};

class ContactManager
{
private:
    unordered_map<string, Contact> phoneMap;
    Trie trie;

public:
    void saveTofile()
    {
        ofstream fout("contacts.txt");

        for (auto &pair : phoneMap)
        {
            Contact &c = pair.second;
            fout << c.name << "|"
                 << c.phone << "|"
                 << c.email << "\n";
        }

        fout.close();
    }

    void addContact(string name, string phone, string email)
    {
        if (phoneMap.count(phone))
        {
            cout << "Contact already exists\n";
            return;
        }

        Contact c;
        c.name = name;
        c.phone = phone;
        c.email = email;

        phoneMap[phone] = c;                 // 🔴 HASHING
        trie.insert(name, &phoneMap[phone]); // 🟢 TRIE

        saveTofile();
        cout << "Contact added successfully\n";
    }

    void loadFromFile()
    {
        ifstream fin("contacts.txt");

        if (!fin.is_open())
            return; // file nahi hai toh ignore

        string line;

        while (getline(fin, line))
        {
            string name, phone, email;

            stringstream ss(line);

            getline(ss, name, '|');
            getline(ss, phone, '|');
            getline(ss, email, '|');

            Contact c;
            c.name = name;
            c.phone = phone;
            c.email = email;

            phoneMap[phone] = c;
            trie.insert(name, &phoneMap[phone]);
        }

        fin.close();
    }

    void searchByPhone(string phone)
    {
        if (!phoneMap.count(phone))
        {
            cout << "Contact not found\n";
            return;
        }

        Contact c = phoneMap[phone];
        cout << "Name: " << c.name << endl;
        cout << "Phone: " << c.phone << endl;
        cout << "Email: " << c.email << endl;
    }

    vector<Contact *> searchPrefix(const string &prefix)
    {
        return trie.searchPrefix(prefix);
    }
};

int main()
{
    ContactManager manager;

    manager.loadFromFile();
    int choice;

    while (true)
    {
        cout << "\n===== CONTACT MANAGER =====\n";
        cout << "1. Add Contact\n";
        cout << "2. Search by Phone Number\n";
        cout << "3. Search by Name Prefix\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1)
        {
            string name, phone, email;
            cout << "Enter Name: ";
            cin.ignore();
            getline(cin, name);

            cout << "Enter Phone: ";
            getline(cin, phone);

            cout << "Enter Email: ";
            getline(cin, email);

            manager.addContact(name, phone, email);
        }
        else if (choice == 2)
        {
            string phone;
            cout << "Enter Phone Number: ";
            cin >> phone;
            manager.searchByPhone(phone);
        }
        else if (choice == 3)
        {
            string prefix;
            cout << "Enter Name Prefix: ";
            cin >> prefix;

            vector<Contact *> result = manager.searchPrefix(prefix);

            if (result.empty())
            {
                cout << "No contacts found\n";
            }
            else
            {
                for (auto c : result)
                {
                    cout << "Name: " << c->name
                         << ", Phone: " << c->phone
                         << ", Email: " << c->email << endl;
                }
            }
        }
        else if (choice == 4)
        {
            cout << "Exiting...\n";
            break;
        }
        else
        {
            cout << "Invalid choice\n";
        }
    }

    return 0;
}
