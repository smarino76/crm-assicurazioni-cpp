#ifndef CLIENTE_H
#define CLIENTE_H

#include <string>

// Un cliente della compagnia assicurativa.
// I dati sono privati (incapsulamento): si leggono con i metodi get.
class Cliente {
private:
    int id;
    std::string nome;
    std::string cognome;
    std::string codiceFiscale;
    std::string email;
    std::string telefono;

public:
    Cliente(int id, const std::string& nome, const std::string& cognome,
            const std::string& codiceFiscale, const std::string& email,
            const std::string& telefono);

    int getId() const;
    std::string getNome() const;
    std::string getCognome() const;
    std::string getCodiceFiscale() const;
    std::string getEmail() const;
    std::string getTelefono() const;

    // Setter usati dalla modifica del cliente (ID e codice fiscale restano fissi).
    void setNome(const std::string& nome);
    void setCognome(const std::string& cognome);
    void setEmail(const std::string& email);
    void setTelefono(const std::string& telefono);

    // Stampa il cliente su una riga, in modo leggibile.
    void stampa() const;
};

#endif
