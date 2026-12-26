#ifndef POLIZZA_H
#define POLIZZA_H

#include <string>

// Stato di una polizza.
enum class StatoPolizza { Attiva, Scaduta, Sospesa };

// Classe base ASTRATTA per le polizze.
// Non si puo' creare una Polizza generica: esistono solo i tipi concreti
// (Auto, Casa, Vita), che ereditano da questa classe.
// Il premio si calcola in modo diverso per ogni tipo: e' il polimorfismo,
// ottenuto con la funzione virtuale pura calcolaPremio().
class Polizza {
protected:
    int id;
    int idCliente;
    std::string dataInizio;  // formato AAAA-MM-GG
    std::string dataFine;    // formato AAAA-MM-GG
    double premioBase;       // premio annuo di partenza, in euro
    StatoPolizza stato;

public:
    Polizza(int id, int idCliente, const std::string& dataInizio,
            const std::string& dataFine, double premioBase, StatoPolizza stato);

    // Distruttore virtuale: serve perche' le polizze sono usate
    // tramite puntatori alla classe base.
    virtual ~Polizza();

    int getId() const;
    int getIdCliente() const;
    std::string getDataInizio() const;
    std::string getDataFine() const;
    double getPremioBase() const;
    StatoPolizza getStato() const;
    void setStato(StatoPolizza nuovoStato);

    // Funzioni virtuali pure: ogni tipo di polizza le realizza a modo suo.
    virtual std::string getTipo() const = 0;        // "auto", "casa", "vita"
    virtual std::string getDettaglio() const = 0;   // targa, indirizzo, beneficiario
    virtual double calcolaPremio() const = 0;       // premio annuo finale

    virtual void stampa() const;
};

// Polizza auto: il dettaglio e' la targa, premio con maggiorazione del 10%.
class PolizzaAuto : public Polizza {
private:
    std::string targa;

public:
    PolizzaAuto(int id, int idCliente, const std::string& dataInizio,
                const std::string& dataFine, double premioBase,
                StatoPolizza stato, const std::string& targa);

    std::string getTipo() const override;
    std::string getDettaglio() const override;
    double calcolaPremio() const override;
};

// Polizza casa: il dettaglio e' l'indirizzo, premio con sconto del 5%.
class PolizzaCasa : public Polizza {
private:
    std::string indirizzo;

public:
    PolizzaCasa(int id, int idCliente, const std::string& dataInizio,
                const std::string& dataFine, double premioBase,
                StatoPolizza stato, const std::string& indirizzo);

    std::string getTipo() const override;
    std::string getDettaglio() const override;
    double calcolaPremio() const override;
};

// Polizza vita: il dettaglio e' il beneficiario, premio con maggiorazione del 20%.
class PolizzaVita : public Polizza {
private:
    std::string beneficiario;

public:
    PolizzaVita(int id, int idCliente, const std::string& dataInizio,
                const std::string& dataFine, double premioBase,
                StatoPolizza stato, const std::string& beneficiario);

    std::string getTipo() const override;
    std::string getDettaglio() const override;
    double calcolaPremio() const override;
};

// Conversioni tra stato e testo (per menu e file CSV).
std::string statoPolizzaToString(StatoPolizza stato);
bool stringToStatoPolizza(const std::string& testo, StatoPolizza& stato);

#endif
