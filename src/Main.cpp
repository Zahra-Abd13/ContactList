#include "globals.h"
#include "functions.h"
#include <QApplication>
int main(int argc, char *argv[]) {
    contacts_file.load_from_file(manager);
    QApplication app(argc, argv);
    window = new widget();
    add_contact_window = new widget();
    inside_contact= new widget();
    first_page = new vbox();
    second_page = new vbox();  
    window->resize(400, 300);
    window->setWindowTitle("Search for contancts");
    add_contact_window->setWindowTitle("Add a new contact");
    inside_contact->setWindowTitle("Contact Information");


    favorite_checkbox = new check_box("See favorites",window);
    QObject::connect(favorite_checkbox ,&check_box::toggled, &update_list);
    
    name_field = new field(add_contact_window);
    name_field->setPlaceholderText("Enter contact's name");

    Email_field = new field(add_contact_window);
    Email_field->setPlaceholderText("Enter contact's Email");
    
    Phone_field = new field(add_contact_window);
    Phone_field->setPlaceholderText("Enter contact's Phone");

    button* add_contact_button = new button(add_contact_window);
    add_contact_button->setText("Add contact");
    QObject::connect(add_contact_button , &button::clicked , &add_contact);

    button* return_button = new button(add_contact_window);
    return_button->setText("Return");
    QObject::connect(return_button , &button::clicked , &return_to_page);

    inside_name = new field(inside_contact);
    inside_number = new field(inside_contact);
    inside_email = new field(inside_contact);
    inside_name_label = new label(inside_contact);
    inside_email_label = new label(inside_contact);
    inside_number_label = new label(inside_contact);
    button* name_edit = new button(inside_contact);
    button* email_edit = new button(inside_contact);
    button* number_edit = new button(inside_contact);
    
    name_edit->setText("Edit Name");
    email_edit->setText("Edit Email");
    number_edit->setText("Edit Number");
    QObject::connect(name_edit, & button::clicked , &edit_name);
    QObject::connect(email_edit, & button::clicked , &edit_email);
    QObject::connect(number_edit, & button::clicked , &edit_number);

    button* delete_button = new button(inside_contact);
    delete_button->setText("Delete");
    QObject::connect(delete_button , &button::clicked , &delete_contact);

    button* add_to_favourites = new button(inside_contact);
    add_to_favourites->setText("Toggle favourite");
    QObject::connect(add_to_favourites , &button::clicked , &add_contact_to_favourites);
    favorite_label = new label(inside_contact);
    
    hbox* name_box = new hbox();
    name_box->addWidget(inside_name_label);
    name_box->addWidget(inside_name);
    name_box->addWidget(name_edit);
    hbox* email_box = new hbox();
    email_box->addWidget(inside_email_label);
    email_box->addWidget(inside_email);
    email_box->addWidget(email_edit);
    hbox* number_box = new hbox();
    number_box->addWidget(inside_number_label);
    number_box->addWidget(inside_number);
    number_box->addWidget(number_edit);
    button* return_button2 = new button(inside_contact);
    vbox* contact_info = new vbox();
    contact_info->addLayout(name_box);
    contact_info->addLayout(email_box);
    contact_info->addLayout(number_box);
    contact_info->addWidget(favorite_label);
    contact_info->addWidget(return_button2);
    contact_info->addWidget(delete_button);
    contact_info->addWidget(add_to_favourites);
    inside_contact->setLayout(contact_info);
    
    return_button2->setText("Return");
    QObject::connect(return_button2 , &button::clicked , &return_to_page);

    Search_bar = new field(window);
    Search_bar->setPlaceholderText("Search for contacts");
    second_page->addWidget(name_field);
    second_page->addWidget(Email_field);
    second_page->addWidget(Phone_field);
    second_page->addWidget(add_contact_button);
    second_page->addWidget(return_button);
    add_contact_window->setLayout(second_page);
    scroll = new QScrollArea();
    scroll->setWidgetResizable(true);                    

    
    list_container = new widget();
    list_layout = new vbox(list_container);
    list_layout->setAlignment(Qt::AlignTop);
    list_layout->setSpacing(6);
    list_layout->setContentsMargins(6, 6, 6, 6);
    scroll->setWidget(list_container); 

    QObject::connect(Search_bar , &field::textChanged , &update_list );
    
    button* Add = new button(window);
    Add->setText("Add a new contact");
    QObject::connect(Add , &button::clicked , &switch_to_add );
    first_page->addWidget(Search_bar);
    first_page->addWidget(scroll); 
    first_page->addWidget(Add);
    first_page->addWidget(favorite_checkbox);
    window->setLayout(first_page);
    update_list();   
    window->show();
    return app.exec();

}




