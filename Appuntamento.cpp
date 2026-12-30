#include "Appuntamento.h"
#include <iostream>

Appuntamento::Appuntamento(int id, int idCliente, const std::string& data,
                           const std::string& ora, const std::string& descrizione)
    : id(id), idCliente(idCliente), data(data), ora(ora), descrizione(descrizione) {}

int Appuntamento::getId() const { return id; }
int Appuntamento::getIdCliente() const { return idCliente; }
std::string Appuntamento::getData() const { return data; }
std::string Appuntamento::getOra() const { return ora; }
std::string Appuntamento::getDescrizione() const { return descrizione; }

void Appuntamento::stampa() const {
    std::cout << "[" << id << "] Cliente " << idCliente << " | " << data << " " << ora
              << " | " << descrizione << "\n";
}
