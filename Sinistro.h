#ifndef SINISTRO_H
#define SINISTRO_H

#include <string>

// Stato di un sinistro.
enum class StatoSinistro { Aperto, InValutazione, Approvato, Rifiutato, Chiuso };

// Un sinistro collegato a una polizza.
class Sinistro {
private:
    int id;
    int idPolizza;
    std::string data;          // formato AAAA-MM-GG
    std::string descrizione;
    double importoRichiesto;   // in euro
    StatoSinistro stato;

public:
    Sinistro(int id, int idPolizza, const std::string& data,
             const std::string& descrizione, double importoRichiesto,
             StatoSinistro stato);

    int getId() const;
    int getIdPolizza() const;
    std::string getData() const;
    std::string getDescrizione() const;
    double getImportoRichiesto() const;
    StatoSinistro getStato() const;
    void setStato(StatoSinistro nuovoStato);

    void stampa() const;
};

// Conversioni tra stato e testo (per menu e file CSV).
std::string statoSinistroToString(StatoSinistro stato);
bool stringToStatoSinistro(const std::string& testo, StatoSinistro& stato);

#endif
