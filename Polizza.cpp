#include "Polizza.h"
#include <iostream>
#include <iomanip>

Polizza::Polizza(int id, int idCliente, const std::string& dataInizio,
                 const std::string& dataFine, double premioBase, StatoPolizza stato)
    : id(id), idCliente(idCliente), dataInizio(dataInizio), dataFine(dataFine),
      premioBase(premioBase), stato(stato) {}

Polizza::~Polizza() {}

int Polizza::getId() const { return id; }
int Polizza::getIdCliente() const { return idCliente; }
std::string Polizza::getDataInizio() const { return dataInizio; }
std::string Polizza::getDataFine() const { return dataFine; }
double Polizza::getPremioBase() const { return premioBase; }
StatoPolizza Polizza::getStato() const { return stato; }
void Polizza::setStato(StatoPolizza nuovoStato) { stato = nuovoStato; }

void Polizza::stampa() const {
    std::cout << "[" << id << "] " << getTipo()
              << " | cliente " << idCliente
              << " | " << dataInizio << " -> " << dataFine
              << " | premio " << std::fixed << std::setprecision(2)
              << calcolaPremio() << " euro"
              << " | stato: " << statoPolizzaToString(stato)
              << " | dettaglio: " << getDettaglio() << "\n";
}

// --- PolizzaAuto ---
PolizzaAuto::PolizzaAuto(int id, int idCliente, const std::string& dataInizio,
                         const std::string& dataFine, double premioBase,
                         StatoPolizza stato, const std::string& targa)
    : Polizza(id, idCliente, dataInizio, dataFine, premioBase, stato), targa(targa) {}

std::string PolizzaAuto::getTipo() const { return "auto"; }
std::string PolizzaAuto::getDettaglio() const { return targa; }
double PolizzaAuto::calcolaPremio() const { return premioBase * 1.10; }

// --- PolizzaCasa ---
PolizzaCasa::PolizzaCasa(int id, int idCliente, const std::string& dataInizio,
                         const std::string& dataFine, double premioBase,
                         StatoPolizza stato, const std::string& indirizzo)
    : Polizza(id, idCliente, dataInizio, dataFine, premioBase, stato), indirizzo(indirizzo) {}

std::string PolizzaCasa::getTipo() const { return "casa"; }
std::string PolizzaCasa::getDettaglio() const { return indirizzo; }
double PolizzaCasa::calcolaPremio() const { return premioBase * 0.95; }

// --- PolizzaVita ---
PolizzaVita::PolizzaVita(int id, int idCliente, const std::string& dataInizio,
                         const std::string& dataFine, double premioBase,
                         StatoPolizza stato, const std::string& beneficiario)
    : Polizza(id, idCliente, dataInizio, dataFine, premioBase, stato), beneficiario(beneficiario) {}

std::string PolizzaVita::getTipo() const { return "vita"; }
std::string PolizzaVita::getDettaglio() const { return beneficiario; }
double PolizzaVita::calcolaPremio() const { return premioBase * 1.20; }

// --- Conversioni stato <-> testo ---
std::string statoPolizzaToString(StatoPolizza stato) {
    switch (stato) {
        case StatoPolizza::Attiva:  return "attiva";
        case StatoPolizza::Scaduta: return "scaduta";
        case StatoPolizza::Sospesa: return "sospesa";
    }
    return "attiva";
}

bool stringToStatoPolizza(const std::string& testo, StatoPolizza& stato) {
    if (testo == "attiva")  { stato = StatoPolizza::Attiva;  return true; }
    if (testo == "scaduta") { stato = StatoPolizza::Scaduta; return true; }
    if (testo == "sospesa") { stato = StatoPolizza::Sospesa; return true; }
    return false;
}
