#include "FileManager.h"

void FileManager::save_to_file(ContactManager& manager)
{
    ofstream file("contacts.txt");

    vector<Contact> all = manager.get_all_contacts();

    for(auto& c : all)
    {
        file << c.get_name() << ","
             << c.get_phone_number() << ","
             << c.get_email() << endl;
    }

    file.close();
}

void FileManager::load_from_file(ContactManager& manager)
{
    ifstream file("contacts.txt");

    string line;

    while(getline(file, line))
    {
        stringstream ss(line);

        string name;
        string phone;
        string email;

        getline(ss, name, ',');
        getline(ss, phone, ',');
        getline(ss, email, ',');

        manager.add_contact(name, phone, email);
    }

    file.close();
}