#include "globals.h"
#include "functions.h"
#include <QPushButton>

void update_list()
{
    delete list_container;
    list_container = new widget();
    
    list_layout = new vbox(list_container);
    list_layout->setAlignment(Qt::AlignTop);
    list_layout->setSpacing(6);
    list_layout->setContentsMargins(6, 6, 6, 6);
    scroll->setWidget(list_container);  

    QString text = Search_bar->text();
    vector<Contact*> results = manager.search_contact(text.toStdString());

    
   for (size_t i = 0; i < results.size(); i++)
{if((favorite_checkbox->isChecked() && results[i]->is_favorite()) || !(favorite_checkbox->isChecked())){
    button* contact_card = new button(list_container);
    contact_card->setMinimumHeight(70);
    contact_card->setStyleSheet(
        "QPushButton { background-color: #34495e; border-radius: 8px; margin: 2px; text-align: left; }"
    );

    vbox* card_layout = new vbox(contact_card);
    card_layout->setContentsMargins(10, 8, 10, 8);

    label* name_lbl  = new label("👤 " + QString::fromStdString(results[i]->get_name()));
    label* email_lbl = new label("✉️ " + QString::fromStdString(results[i]->get_email()));
    name_lbl->setStyleSheet("font-weight: bold; font-size: 16px; color: white;");
    email_lbl->setStyleSheet("color: white;");

    card_layout->addWidget(name_lbl);
    card_layout->addWidget(email_lbl);
    list_layout->addWidget(contact_card);

    
    Contact* captured = results[i];
    QObject::connect(contact_card, &button::clicked, [captured]() {
        handle_card_click(captured);
    });
}
contacts_file.save_to_file(manager);
}
}
void add_contact(){
    QString name = name_field->text();
    QString email = Email_field->text();
    QString phone = Phone_field->text();
    manager.add_contact(name.toStdString(), phone.toStdString(), email.toStdString());
}
void switch_to_add()
{
    window->hide();
    add_contact_window->show();
}
void return_to_page()
{
    add_contact_window->hide();
    inside_contact->hide();
    update_list(); 
    window->show();
}
void handle_card_click(Contact* contact)
{ 
    window->hide();
    
    current_contact  = contact;
    inside_name->setPlaceholderText(QString::fromStdString(current_contact->get_name()));
    inside_email->setPlaceholderText(QString::fromStdString(current_contact->get_email()));
    inside_number->setPlaceholderText(QString::fromStdString(current_contact->get_phone_number()));
    inside_name_label->setText(QString::fromStdString(current_contact->get_name()));
    inside_email_label->setText(QString::fromStdString(current_contact->get_email()));
    favorite_label->setText((current_contact->is_favorite())?"⭐Favorite":"");
    inside_number_label->setText(QString::fromStdString(current_contact->get_phone_number()));
    inside_contact->show();
    contacts_file.save_to_file(manager);
    
}

void add_contact_to_favourites(){
    (*current_contact).toggle_favorite();
    favorite_label->setText((current_contact->is_favorite())?"⭐Favorite":"");
}

void edit_name()
{
    manager.update_by_name(current_contact->get_name(),inside_name->text().toStdString());
    current_contact->set_name(inside_name->text().toStdString());
    handle_card_click(current_contact);
}
void edit_email()
{
    current_contact->set_email(inside_email->text().toStdString());
    handle_card_click(current_contact);

}
void edit_number()
{
    current_contact->set_phone_number(inside_number->text().toStdString());
    handle_card_click(current_contact);
}
void delete_contact(){
    manager.delete_contact(current_contact->get_name());
    return_to_page();
}
