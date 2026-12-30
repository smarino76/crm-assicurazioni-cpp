#ifndef CRM_H
#define CRM_H

#include <string>
#include <vector>
#include <memory>
#include "Cliente.h"
#include "Polizza.h"
#include "Sinistro.h"
#include "Appuntamento.h"

// Il gestore del CRM: contiene le collezioni di clienti, polizze e sinistri
// e offre le operazioni richieste (inserimento, ricerca, report, CSV).
//
// Le polizze sono std::unique_ptr alla classe base Polizza: cosi' nella stessa
// collezione convivono PolizzaAuto, PolizzaCasa e PolizzaVita, e la chiamata
// calcolaPremio() usa la versione giusta per ogni tipo (polimorfismo).
// Ogni unique_ptr e' il proprietario unico della polizza e la libera automaticamente.
// Esito dell'eliminazione di un cliente, con motivo distinguibile.
enum class EsitoEliminazioneCliente {
    Eliminato,
    NonEsiste,
    HaPolizzeOAppuntamenti
};

class CRM {
private:
    std::vector<Cliente> clienti;
    std::vector<std::unique_ptr<Polizza>> polizze;
    std::vector<Sinistro> sinistri;
    std::vector<Appuntamento> appuntamenti;

public:
    CRM();

    // --- Inserimento (restituisce false e spiega l'errore se non va bene) ---
    bool aggiungiCliente(const Cliente& cliente);
    // Restituisce il cliente con l'ID indicato, oppure nullptr se non esiste.
    const Cliente* trovaCliente(int id) const;
    // Modifica nome, cognome, email e telefono; false se l'ID non esiste.
    bool modificaCliente(int id, const std::string& nome, const std::string& cognome,
                         const std::string& email, const std::string& telefono);
    // Elimina il cliente solo se non ha polizze collegate; in numeroPolizze
    // viene scritto quante polizze ha (0 se eliminato o inesistente).
    EsitoEliminazioneCliente eliminaCliente(int id, int& numeroPolizze, int& numeroAppuntamenti);
    bool aggiungiPolizza(std::unique_ptr<Polizza> polizza);   // il CRM diventa proprietario del puntatore
    bool aggiungiSinistro(const Sinistro& sinistro);
    bool aggiungiAppuntamento(const Appuntamento& appuntamento);

    // --- Esistenza ---
    bool esisteCliente(int id) const;
    bool esistePolizza(int id) const;
    bool esisteSinistro(int id) const;

    // --- Elenchi completi ---
    void stampaClienti() const;
    void stampaPolizze() const;
    void stampaSinistri() const;
    void stampaAppuntamenti() const;
    void appuntamentiDiCliente(int idCliente) const;

    // --- Ricerca e filtri ---
    // Ricerca per nome o cognome, senza distinguere maiuscole e minuscole.
    void cercaClientePerNomeOCognome(const std::string& testo) const;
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
    bool esportaAppuntamenti(const std::string& percorso) const;
    bool importaClienti(const std::string& percorso);
    bool importaPolizze(const std::string& percorso);
    bool importaSinistri(const std::string& percorso);
    bool importaAppuntamenti(const std::string& percorso);
};

#endif
