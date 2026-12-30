#include "Cliente.h"
#include <iostream>

Cliente::Cliente(int id, const std::string& nome, const std::string& cognome,
                 const std::string& codiceFiscale, const std::string& email,
                 const std::string& telefono)
    : id(id), nome(nome), cognome(cognome), codiceFiscale(codiceFiscale),
      email(email), telefono(telefono) {}

int Cliente::getId() const { return id; }
std::string Cliente::getNome() const { return nome; }
std::string Cliente::getCognome() const { return cognome; }
std::string Cliente::getCodiceFiscale() const { return codiceFiscale; }
std::string Cliente::getEmail() const { return email; }
std::string Cliente::getTelefono() const { return telefono; }

void Cliente::setNome(const std::string& nome) { this->nome = nome; }
void Cliente::setCognome(const std::string& cognome) { this->cognome = cognome; }
void Cliente::setEmail(const std::string& email) { this->email = email; }
void Cliente::setTelefono(const std::string& telefono) { this->telefono = telefono; }

void Cliente::stampa() const {
    std::cout << "[" << id << "] " << cognome << " " << nome
              << " | CF: " << codiceFiscale
              << " | " << email
              << " | Tel: " << telefono << "\n";
}
