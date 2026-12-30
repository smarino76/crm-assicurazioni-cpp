#include "CRM.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <iomanip>

CRM::CRM() {}

CRM::~CRM() {
    // Libero la memoria delle polizze create con new.
    for (Polizza* p : polizze) {
        delete p;
    }
}

// ---------------- Inserimento ----------------

bool CRM::aggiungiCliente(const Cliente& cliente) {
    if (esisteCliente(cliente.getId())) {
        std::cout << "Errore: esiste gia' un cliente con ID " << cliente.getId() << ".\n";
        return false;
    }
    clienti.push_back(cliente);
    return true;
}

bool CRM::aggiungiPolizza(Polizza* polizza) {
    if (esistePolizza(polizza->getId())) {
        std::cout << "Errore: esiste gia' una polizza con ID " << polizza->getId() << ".\n";
        delete polizza;
        return false;
    }
    if (!esisteCliente(polizza->getIdCliente())) {
        std::cout << "Errore: il cliente " << polizza->getIdCliente()
                  << " non esiste, polizza non inserita.\n";
        delete polizza;
        return false;
    }
    polizze.push_back(polizza);
    return true;
}

const Cliente* CRM::trovaCliente(int id) const {
    for (const Cliente& c : clienti) {
        if (c.getId() == id) return &c;
    }
    return nullptr;
}

bool CRM::modificaCliente(int id, const std::string& nome, const std::string& cognome,
                          const std::string& email, const std::string& telefono) {
    for (Cliente& c : clienti) {
        if (c.getId() == id) {
            c.setNome(nome);
            c.setCognome(cognome);
            c.setEmail(email);
            c.setTelefono(telefono);
            return true;
        }
    }
    return false;
}

EsitoEliminazioneCliente CRM::eliminaCliente(int id, int& numeroPolizze, int& numeroAppuntamenti) {
    numeroPolizze = 0;
    numeroAppuntamenti = 0;
    auto it = std::find_if(clienti.begin(), clienti.end(),
                           [id](const Cliente& c) { return c.getId() == id; });
    if (it == clienti.end()) return EsitoEliminazioneCliente::NonEsiste;
    for (const Polizza* polizza : polizze) {
        if (polizza->getIdCliente() == id) ++numeroPolizze;
    }
    for (const Appuntamento& appuntamento : appuntamenti) {
        if (appuntamento.getIdCliente() == id) ++numeroAppuntamenti;
    }
    // Non si elimina un cliente con polizze o appuntamenti collegati, per
    // non lasciare dati orfani: vanno prima risolti.
    if (numeroPolizze > 0 || numeroAppuntamenti > 0)
        return EsitoEliminazioneCliente::HaPolizzeOAppuntamenti;
    clienti.erase(it);
    return EsitoEliminazioneCliente::Eliminato;
}

bool CRM::aggiungiSinistro(const Sinistro& sinistro) {
    if (esisteSinistro(sinistro.getId())) {
        std::cout << "Errore: esiste gia' un sinistro con ID " << sinistro.getId() << ".\n";
        return false;
    }
    if (!esistePolizza(sinistro.getIdPolizza())) {
        std::cout << "Errore: la polizza " << sinistro.getIdPolizza()
                  << " non esiste, sinistro non inserito.\n";
        return false;
    }
    sinistri.push_back(sinistro);
    return true;
}

// ---------------- Esistenza ----------------

bool CRM::esisteCliente(int id) const {
    for (const Cliente& c : clienti) {
        if (c.getId() == id) return true;
    }
    return false;
}

bool CRM::esistePolizza(int id) const {
    for (Polizza* p : polizze) {
        if (p->getId() == id) return true;
    }
    return false;
}

bool CRM::esisteSinistro(int id) const {
    for (const Sinistro& s : sinistri) {
        if (s.getId() == id) return true;
    }
    return false;
}

// ---------------- Elenchi ----------------

void CRM::stampaClienti() const {
    if (clienti.empty()) { std::cout << "Nessun cliente presente.\n"; return; }
    for (const Cliente& c : clienti) c.stampa();
}

void CRM::stampaPolizze() const {
    if (polizze.empty()) { std::cout << "Nessuna polizza presente.\n"; return; }
    for (Polizza* p : polizze) p->stampa();
}

void CRM::stampaSinistri() const {
    if (sinistri.empty()) { std::cout << "Nessun sinistro presente.\n"; return; }
    for (const Sinistro& s : sinistri) s.stampa();
}

// ---------------- Ricerca e filtri ----------------

namespace {
// Converte una stringa in minuscolo per confronti senza distinzione
// tra maiuscole e minuscole.
std::string inMinuscolo(const std::string& testo) {
    std::string risultato = testo;
    std::transform(risultato.begin(), risultato.end(), risultato.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return risultato;
}
}  // namespace

void CRM::cercaClientePerNomeOCognome(const std::string& testo) const {
    std::string cercato = inMinuscolo(testo);
    bool trovato = false;
    for (const Cliente& c : clienti) {
        if (inMinuscolo(c.getNome()) == cercato ||
            inMinuscolo(c.getCognome()) == cercato) {
            c.stampa();
            trovato = true;
        }
    }
    if (!trovato)
        std::cout << "Nessun cliente trovato con nome o cognome '" << testo << "'.\n";
}

void CRM::polizzeDiCliente(int idCliente) const {
    bool trovato = false;
    for (Polizza* p : polizze) {
        if (p->getIdCliente() == idCliente) {
            p->stampa();
            trovato = true;
        }
    }
    if (!trovato) std::cout << "Nessuna polizza per il cliente " << idCliente << ".\n";
}

void CRM::polizzePerTipo(const std::string& tipo) const {
    bool trovato = false;
    for (Polizza* p : polizze) {
        if (p->getTipo() == tipo) {
            p->stampa();
            trovato = true;
        }
    }
    if (!trovato) std::cout << "Nessuna polizza di tipo " << tipo << ".\n";
}

void CRM::polizzePerStato(StatoPolizza stato) const {
    bool trovato = false;
    for (Polizza* p : polizze) {
        if (p->getStato() == stato) {
            p->stampa();
            trovato = true;
        }
    }
    if (!trovato) std::cout << "Nessuna polizza con stato "
                             << statoPolizzaToString(stato) << ".\n";
}

void CRM::polizzeInScadenzaEntro(const std::string& dataLimite) const {
    // Le date sono in formato AAAA-MM-GG: il confronto tra stringhe
    // funziona come confronto tra date.
    bool trovato = false;
    for (Polizza* p : polizze) {
        if (p->getStato() == StatoPolizza::Attiva && p->getDataFine() <= dataLimite) {
            p->stampa();
            trovato = true;
        }
    }
    if (!trovato) std::cout << "Nessuna polizza attiva in scadenza entro "
                             << dataLimite << ".\n";
}

void CRM::sinistriPerStato(StatoSinistro stato) const {
    bool trovato = false;
    for (const Sinistro& s : sinistri) {
        if (s.getStato() == stato) {
            s.stampa();
            trovato = true;
        }
    }
    if (!trovato) std::cout << "Nessun sinistro con stato "
                             << statoSinistroToString(stato) << ".\n";
}

// ---------------- Modifica stato ----------------

bool CRM::cambiaStatoPolizza(int id, StatoPolizza nuovoStato) {
    for (Polizza* p : polizze) {
        if (p->getId() == id) {
            p->setStato(nuovoStato);
            std::cout << "Polizza " << id << " aggiornata: stato "
                      << statoPolizzaToString(nuovoStato) << ".\n";
            return true;
        }
    }
    std::cout << "Errore: polizza " << id << " non trovata.\n";
    return false;
}

bool CRM::cambiaStatoSinistro(int id, StatoSinistro nuovoStato) {
    for (Sinistro& s : sinistri) {
        if (s.getId() == id) {
            s.setStato(nuovoStato);
            std::cout << "Sinistro " << id << " aggiornato: stato "
                      << statoSinistroToString(nuovoStato) << ".\n";
            return true;
        }
    }
    std::cout << "Errore: sinistro " << id << " non trovato.\n";
    return false;
}

// ---------------- Report ----------------

void CRM::reportClientiConPolizzeAttive() const {
    std::cout << "Clienti con almeno una polizza attiva:\n";
    bool trovato = false;
    for (const Cliente& c : clienti) {
        int attive = 0;
        for (Polizza* p : polizze) {
            if (p->getIdCliente() == c.getId() && p->getStato() == StatoPolizza::Attiva) {
                attive++;
            }
        }
        if (attive > 0) {
            std::cout << "  ";
            c.stampa();
            std::cout << "      polizze attive: " << attive << "\n";
            trovato = true;
        }
    }
    if (!trovato) std::cout << "  nessuno.\n";
}

void CRM::reportSinistriAperti() const {
    std::cout << "Sinistri aperti o in valutazione:\n";
    bool trovato = false;
    for (const Sinistro& s : sinistri) {
        if (s.getStato() == StatoSinistro::Aperto ||
            s.getStato() == StatoSinistro::InValutazione) {
            std::cout << "  ";
            s.stampa();
            trovato = true;
        }
    }
    if (!trovato) std::cout << "  nessuno.\n";
}

void CRM::reportTotali() const {
    double totalePremi = 0.0;
    for (Polizza* p : polizze) {
        if (p->getStato() == StatoPolizza::Attiva) {
            totalePremi += p->calcolaPremio();
        }
    }
    double totaleImporti = 0.0;
    for (const Sinistro& s : sinistri) {
        totaleImporti += s.getImportoRichiesto();
    }
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Clienti: " << clienti.size() << "\n";
    std::cout << "Polizze: " << polizze.size() << "\n";
    std::cout << "Sinistri: " << sinistri.size() << "\n";
    std::cout << "Totale premi annui (polizze attive): " << totalePremi << " euro\n";
    std::cout << "Totale importi richiesti (sinistri): " << totaleImporti << " euro\n";
}

// ---------------- File CSV ----------------
// Separatore ';' (punto e virgola): cosi' le virgole dentro le descrizioni
// o gli indirizzi non rompono le colonne. Ogni file ha la riga di intestazione.

bool CRM::aggiungiAppuntamento(const Appuntamento& appuntamento) {
    for (const Appuntamento& a : appuntamenti) {
        if (a.getId() == appuntamento.getId()) {
            std::cout << "Errore: esiste gia' un appuntamento con ID " << appuntamento.getId() << ".\n";
            return false;
        }
    }
    if (!esisteCliente(appuntamento.getIdCliente())) {
        std::cout << "Errore: nessun cliente con ID " << appuntamento.getIdCliente() << ".\n";
        return false;
    }
    appuntamenti.push_back(appuntamento);
    return true;
}

void CRM::stampaAppuntamenti() const {
    if (appuntamenti.empty()) {
        std::cout << "Nessun appuntamento registrato.\n";
        return;
    }
    for (const Appuntamento& a : appuntamenti) a.stampa();
}

void CRM::appuntamentiDiCliente(int idCliente) const {
    bool trovato = false;
    for (const Appuntamento& a : appuntamenti) {
        if (a.getIdCliente() == idCliente) {
            a.stampa();
            trovato = true;
        }
    }
    if (!trovato)
        std::cout << "Nessun appuntamento per il cliente " << idCliente << ".\n";
}

bool CRM::esportaClienti(const std::string& percorso) const {
    std::ofstream file(percorso);
    if (!file) {
        std::cout << "Errore: impossibile scrivere il file " << percorso << ".\n";
        return false;
    }
    file << "id;nome;cognome;codice_fiscale;email;telefono\n";
    for (const Cliente& c : clienti) {
        file << c.getId() << ";" << c.getNome() << ";" << c.getCognome() << ";"
             << c.getCodiceFiscale() << ";" << c.getEmail() << ";"
             << c.getTelefono() << "\n";
    }
    file.flush();
    if (!file) return false;
    std::cout << "Esportati " << clienti.size() << " clienti in " << percorso << ".\n";
    return true;
}

bool CRM::esportaPolizze(const std::string& percorso) const {
    std::ofstream file(percorso);
    if (!file) {
        std::cout << "Errore: impossibile scrivere il file " << percorso << ".\n";
        return false;
    }
    file << "id;id_cliente;tipo;data_inizio;data_fine;premio_base;stato;dettaglio\n";
    for (Polizza* p : polizze) {
        file << p->getId() << ";" << p->getIdCliente() << ";" << p->getTipo() << ";"
             << p->getDataInizio() << ";" << p->getDataFine() << ";"
             << std::fixed << std::setprecision(2) << p->getPremioBase() << ";"
             << statoPolizzaToString(p->getStato()) << ";"
             << p->getDettaglio() << "\n";
    }
    file.flush();
    if (!file) return false;
    std::cout << "Esportate " << polizze.size() << " polizze in " << percorso << ".\n";
    return true;
}

bool CRM::esportaSinistri(const std::string& percorso) const {
    std::ofstream file(percorso);
    if (!file) {
        std::cout << "Errore: impossibile scrivere il file " << percorso << ".\n";
        return false;
    }
    file << "id;id_polizza;data;descrizione;importo_richiesto;stato\n";
    for (const Sinistro& s : sinistri) {
        file << s.getId() << ";" << s.getIdPolizza() << ";" << s.getData() << ";"
             << s.getDescrizione() << ";"
             << std::fixed << std::setprecision(2) << s.getImportoRichiesto() << ";"
             << statoSinistroToString(s.getStato()) << "\n";
    }
    file.flush();
    if (!file) return false;
    std::cout << "Esportati " << sinistri.size() << " sinistri in " << percorso << ".\n";
    return true;
}

// Divide una riga CSV in campi usando il separatore ';'.
static std::vector<std::string> dividiRiga(const std::string& riga) {
    std::vector<std::string> campi;
    std::stringstream ss(riga);
    std::string campo;
    while (std::getline(ss, campo, ';')) {
        campi.push_back(campo);
    }
    return campi;
}

bool CRM::importaClienti(const std::string& percorso) {
    std::ifstream file(percorso);
    if (!file) return false;
    std::string riga;
    std::getline(file, riga);
    int importati = 0;
    while (std::getline(file, riga)) {
        if (riga.empty()) continue;
        std::vector<std::string> c = dividiRiga(riga);
        if (c.size() != 6) {
            std::cout << "Riga ignorata (campi errati): " << riga << "\n";
            continue;
        }
        try {
            Cliente cliente(std::stoi(c[0]), c[1], c[2], c[3], c[4], c[5]);
            if (aggiungiCliente(cliente)) ++importati;
        } catch (const std::exception&) {
            std::cout << "Riga ignorata (valore numerico non valido): " << riga << "\n";
        }
    }
    std::cout << "Importati " << importati << " clienti da " << percorso << ".\n";
    return true;
}

bool CRM::importaPolizze(const std::string& percorso) {
    std::ifstream file(percorso);
    if (!file) return false;
    std::string riga;
    std::getline(file, riga);
    int importate = 0;
    while (std::getline(file, riga)) {
        if (riga.empty()) continue;
        std::vector<std::string> c = dividiRiga(riga);
        if (c.size() != 8) {
            std::cout << "Riga ignorata (campi errati): " << riga << "\n";
            continue;
        }
        StatoPolizza stato;
        if (!stringToStatoPolizza(c[6], stato)) {
            std::cout << "Riga ignorata (stato non valido): " << riga << "\n";
            continue;
        }
        try {
            int id = std::stoi(c[0]);
            int idCliente = std::stoi(c[1]);
            double premioBase = std::stod(c[5]);
            Polizza* polizza = nullptr;
            if (c[2] == "auto") {
                polizza = new PolizzaAuto(id, idCliente, c[3], c[4], premioBase, stato, c[7]);
            } else if (c[2] == "casa") {
                polizza = new PolizzaCasa(id, idCliente, c[3], c[4], premioBase, stato, c[7]);
            } else if (c[2] == "vita") {
                polizza = new PolizzaVita(id, idCliente, c[3], c[4], premioBase, stato, c[7]);
            } else {
                std::cout << "Riga ignorata (tipo non valido): " << riga << "\n";
                continue;
            }
            if (aggiungiPolizza(polizza)) ++importate;
        } catch (const std::exception&) {
            std::cout << "Riga ignorata (valore numerico non valido): " << riga << "\n";
        }
    }
    std::cout << "Importate " << importate << " polizze da " << percorso << ".\n";
    return true;
}

bool CRM::importaSinistri(const std::string& percorso) {
    std::ifstream file(percorso);
    if (!file) return false;
    std::string riga;
    std::getline(file, riga);
    int importati = 0;
    while (std::getline(file, riga)) {
        if (riga.empty()) continue;
        std::vector<std::string> c = dividiRiga(riga);
        if (c.size() != 6) {
            std::cout << "Riga ignorata (campi errati): " << riga << "\n";
            continue;
        }
        StatoSinistro stato;
        if (!stringToStatoSinistro(c[5], stato)) {
            std::cout << "Riga ignorata (stato non valido): " << riga << "\n";
            continue;
        }
        try {
            Sinistro sinistro(std::stoi(c[0]), std::stoi(c[1]), c[2], c[3],
                              std::stod(c[4]), stato);
            if (aggiungiSinistro(sinistro)) ++importati;
        } catch (const std::exception&) {
            std::cout << "Riga ignorata (valore numerico non valido): " << riga << "\n";
        }
    }
    std::cout << "Importati " << importati << " sinistri da " << percorso << ".\n";
    return true;
}

bool CRM::esportaAppuntamenti(const std::string& percorso) const {
    std::ofstream file(percorso);
    if (!file) return false;
    file << "id;id_cliente;data;ora;descrizione\n";
    for (const Appuntamento& a : appuntamenti) {
        file << a.getId() << ';' << a.getIdCliente() << ';' << a.getData() << ';'
             << a.getOra() << ';' << a.getDescrizione() << "\n";
    }
    file.flush();
    if (!file) return false;
    std::cout << "Esportati " << appuntamenti.size() << " appuntamenti in " << percorso << ".\n";
    return true;
}

bool CRM::importaAppuntamenti(const std::string& percorso) {
    std::ifstream file(percorso);
    if (!file) return false;
    std::string riga;
    std::getline(file, riga);  // intestazione
    int importati = 0;
    while (std::getline(file, riga)) {
        if (riga.empty()) continue;
        std::vector<std::string> campi = dividiRiga(riga);
        if (campi.size() != 5) {
            std::cout << "Riga appuntamento ignorata (campi errati): " << riga << "\n";
            continue;
        }
        try {
            Appuntamento a(std::stoi(campi[0]), std::stoi(campi[1]), campi[2], campi[3], campi[4]);
            if (aggiungiAppuntamento(a)) ++importati;
        } catch (const std::exception&) {
            std::cout << "Riga ignorata (valore numerico non valido): " << riga << "\n";
        }
    }
    std::cout << "Importati " << importati << " appuntamenti da " << percorso << ".\n";
    return true;
}
