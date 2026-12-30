#ifndef APPUNTAMENTO_H
#define APPUNTAMENTO_H

#include <string>

// Appuntamento con un cliente: data e ora sono stringhe nei formati
// AAAA-MM-GG e HH:MM, come le date usate nel resto del progetto.
class Appuntamento {
private:
    int id;
    int idCliente;
    std::string data;
    std::string ora;
    std::string descrizione;

public:
    Appuntamento(int id, int idCliente, const std::string& data,
                 const std::string& ora, const std::string& descrizione);

    int getId() const;
    int getIdCliente() const;
    std::string getData() const;
    std::string getOra() const;
    std::string getDescrizione() const;

    void stampa() const;
};

#endif
