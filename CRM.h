#ifndef CRM_H
#define CRM_H

#include <string>
#include <vector>
#include "Cliente.h"
#include "Polizza.h"
#include "Sinistro.h"

// Il gestore del CRM: contiene le collezioni di clienti, polizze e sinistri
// e offre le operazioni richieste (inserimento, ricerca, report, CSV).
//
// Le polizze sono puntatori alla classe base Polizza: cosi' nella stessa
// collezione convivono PolizzaAuto, PolizzaCasa e PolizzaVita, e la chiamata
// calcolaPremio() usa la versione giusta per ogni tipo (polimorfismo).
// Le polizze sono create con new e liberate con delete nel distruttore.
class CRM {
private:
    std::vector<Cliente> clienti;
    std::vector<Polizza*> polizze;
    std::vector<Sinistro> sinistri;

public:
    CRM();
    ~CRM();

    // --- Inserimento (restituisce false e spiega l'errore se non va bene) ---
    bool aggiungiCliente(const Cliente& cliente);
    bool aggiungiPolizza(Polizza* polizza);   // il CRM diventa proprietario del puntatore
    bool aggiungiSinistro(const Sinistro& sinistro);

    // --- Esistenza ---
    bool esisteCliente(int id) const;
    bool esistePolizza(int id) const;
    bool esisteSinistro(int id) const;

    // --- Elenchi completi ---
    void stampaClienti() const;
    void stampaPolizze() const;
    void stampaSinistri() const;

    // --- Ricerca e filtri ---
    void cercaClientePerCognome(const std::string& cognome) const;
    void polizzeDiCliente(int idCliente) const;
    void polizzePerTipo(const std::string& tipo) const;
    void polizzePerStato(StatoPolizza stato) const;
    void polizzeInScadenzaEntro(const std::string& dataLimite) const;
    void sinistriPerStato(StatoSinistro stato) const;

    // --- Modifica stato ---
    bool cambiaStatoPolizza(int id, StatoPolizza nuovoStato);
    bool cambiaStatoSinistro(int id, StatoSinistro nuovoStato);

    // --- Report ---
    void reportClientiConPolizzeAttive() const;
    void reportSinistriAperti() const;
    void reportTotali() const;

    // --- File CSV (separatore ';', con intestazione) ---
    bool esportaClienti(const std::string& percorso) const;
    bool esportaPolizze(const std::string& percorso) const;
    bool esportaSinistri(const std::string& percorso) const;
    bool importaClienti(const std::string& percorso);
    bool importaPolizze(const std::string& percorso);
    bool importaSinistri(const std::string& percorso);
};

#endif
