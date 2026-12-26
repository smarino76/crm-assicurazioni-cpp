#include "Sinistro.h"
#include <iostream>
#include <iomanip>

Sinistro::Sinistro(int id, int idPolizza, const std::string& data,
                   const std::string& descrizione, double importoRichiesto,
                   StatoSinistro stato)
    : id(id), idPolizza(idPolizza), data(data), descrizione(descrizione),
      importoRichiesto(importoRichiesto), stato(stato) {}

int Sinistro::getId() const { return id; }
int Sinistro::getIdPolizza() const { return idPolizza; }
std::string Sinistro::getData() const { return data; }
std::string Sinistro::getDescrizione() const { return descrizione; }
double Sinistro::getImportoRichiesto() const { return importoRichiesto; }
StatoSinistro Sinistro::getStato() const { return stato; }
void Sinistro::setStato(StatoSinistro nuovoStato) { stato = nuovoStato; }

void Sinistro::stampa() const {
    std::cout << "[" << id << "] polizza " << idPolizza
              << " | " << data
              << " | " << descrizione
              << " | importo " << std::fixed << std::setprecision(2)
              << importoRichiesto << " euro"
              << " | stato: " << statoSinistroToString(stato) << "\n";
}

std::string statoSinistroToString(StatoSinistro stato) {
    switch (stato) {
        case StatoSinistro::Aperto:        return "aperto";
        case StatoSinistro::InValutazione: return "in valutazione";
        case StatoSinistro::Approvato:     return "approvato";
        case StatoSinistro::Rifiutato:     return "rifiutato";
        case StatoSinistro::Chiuso:        return "chiuso";
    }
    return "aperto";
}

bool stringToStatoSinistro(const std::string& testo, StatoSinistro& stato) {
    if (testo == "aperto")         { stato = StatoSinistro::Aperto;        return true; }
    if (testo == "in valutazione") { stato = StatoSinistro::InValutazione; return true; }
    if (testo == "approvato")      { stato = StatoSinistro::Approvato;     return true; }
    if (testo == "rifiutato")      { stato = StatoSinistro::Rifiutato;     return true; }
    if (testo == "chiuso")         { stato = StatoSinistro::Chiuso;        return true; }
    return false;
}
