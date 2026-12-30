// CRM di console per l'impresa ficticia "Assicurazioni Protetti e Sicuri".
// Progetto del corso "Programmazione ad alte prestazioni con C++".
//
// Gestisce clienti, polizze (auto, casa, vita) e sinistri da menu testuale,
// con salvataggio e caricamento su file CSV.

#include <iostream>
#include <string>
#include <cstdlib>
#include <cctype>
#include <limits>
#include "CRM.h"

// ---------- Lettura input con controlli ----------

// Legge un intero: se l'utente scrive altro, chiede di nuovo.
// Fine dell'input (EOF): messaggio chiaro e chiusura ordinata,
// senza cicli infiniti in attesa di dati che non arriveranno.
[[noreturn]] void terminaPerFineInput() {
    std::cout << "\nFine dell'input: chiusura del programma.\n";
    std::exit(0);
}

// Rimuove gli spazi all'inizio e alla fine del testo letto.
std::string rimuoviSpazi(const std::string& testo) {
    std::size_t inizio = 0;
    while (inizio < testo.size() && std::isspace(static_cast<unsigned char>(testo[inizio])))
        ++inizio;
    std::size_t fine = testo.size();
    while (fine > inizio && std::isspace(static_cast<unsigned char>(testo[fine - 1])))
        --fine;
    return testo.substr(inizio, fine - inizio);
}

int leggiIntero(const std::string& messaggio) {
    int valore;
    while (true) {
        std::cout << messaggio;
        if (std::cin >> valore) {
            std::cin.ignore(10000, '\n');
            return valore;
        }
        if (std::cin.eof()) terminaPerFineInput();
        std::cout << "Valore non valido, inserisci un numero intero.\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        if (std::cin.eof()) terminaPerFineInput();
    }
}

// Legge un numero decimale non negativo (premi e importi).
double leggiImporto(const std::string& messaggio) {
    double valore;
    while (true) {
        std::cout << messaggio;
        if (std::cin >> valore) {
            std::cin.ignore(10000, '\n');
            return valore;
        }
        if (std::cin.eof()) terminaPerFineInput();
        std::cout << "Valore non valido, inserisci un numero (es. 250.50).\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        if (std::cin.eof()) terminaPerFineInput();
    }
}

// Legge una riga di testo non vuota (puo' contenere spazi).
std::string leggiTesto(const std::string& messaggio) {
    std::string testo;
    while (true) {
        std::cout << messaggio;
        if (!std::getline(std::cin, testo)) terminaPerFineInput();
        testo = rimuoviSpazi(testo);
        if (testo.empty()) {
            std::cout << "Il campo non puo' essere vuoto.\n";
            continue;
        }
        if (testo.find(';') != std::string::npos) {
            std::cout << "Il carattere ';' non e' consentito (separatore CSV).\n";
            continue;
        }
        return testo;
    }
}

// Legge una data in formato AAAA-MM-GG (controllo semplice di formato).
// Verifica formato AAAA-MM-GG e data reale di calendario
// (giorni per mese e anni bisestili inclusi).
bool dataValida(const std::string& data) {
    if (data.size() != 10 || data[4] != '-' || data[7] != '-') return false;
    for (std::size_t i = 0; i < data.size(); ++i) {
        if (i == 4 || i == 7) continue;
        if (!std::isdigit(static_cast<unsigned char>(data[i]))) return false;
    }
    int anno = std::stoi(data.substr(0, 4));
    int mese = std::stoi(data.substr(5, 2));
    int giorno = std::stoi(data.substr(8, 2));
    if (mese < 1 || mese > 12 || giorno < 1) return false;
    static const int giorniPerMese[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    int massimo = giorniPerMese[mese - 1];
    bool bisestile = (anno % 4 == 0 && anno % 100 != 0) || (anno % 400 == 0);
    if (mese == 2 && bisestile) massimo = 29;
    return giorno <= massimo;
}

std::string leggiData(const std::string& messaggio) {
    while (true) {
        std::string data = leggiTesto(messaggio);
        if (dataValida(data)) return data;
        std::cout << "Data non valida, usa il formato AAAA-MM-GG con una data reale.\n";
    }
}

// Verifica il formato HH:MM con ora 00-23 e minuti 00-59.
bool oraValida(const std::string& ora) {
    if (ora.size() != 5 || ora[2] != ':') return false;
    for (std::size_t i = 0; i < ora.size(); ++i) {
        if (i == 2) continue;
        if (!std::isdigit(static_cast<unsigned char>(ora[i]))) return false;
    }
    int ore = std::stoi(ora.substr(0, 2));
    int minuti = std::stoi(ora.substr(3, 2));
    return ore >= 0 && ore <= 23 && minuti >= 0 && minuti <= 59;
}

std::string leggiOra(const std::string& messaggio) {
    while (true) {
        std::string ora = leggiTesto(messaggio);
        if (oraValida(ora)) return ora;
        std::cout << "Ora non valida, usa il formato HH:MM (00:00-23:59).\n";
    }
}

StatoPolizza leggiStatoPolizza() {
    while (true) {
        std::cout << "Stato polizza: 1=attiva  2=scaduta  3=sospesa\n";
        int scelta = leggiIntero("Scelta: ");
        if (scelta == 1) return StatoPolizza::Attiva;
        if (scelta == 2) return StatoPolizza::Scaduta;
        if (scelta == 3) return StatoPolizza::Sospesa;
        std::cout << "Errore: scelta non valida.\n";
    }
}

StatoSinistro leggiStatoSinistro() {
    while (true) {
        std::cout << "Stato sinistro: 1=aperto  2=in valutazione  3=approvato"
                     "  4=rifiutato  5=chiuso\n";
        int scelta = leggiIntero("Scelta: ");
        if (scelta == 1) return StatoSinistro::Aperto;
        if (scelta == 2) return StatoSinistro::InValutazione;
        if (scelta == 3) return StatoSinistro::Approvato;
        if (scelta == 4) return StatoSinistro::Rifiutato;
        if (scelta == 5) return StatoSinistro::Chiuso;
        std::cout << "Errore: scelta non valida.\n";
    }
}

// ---------- Operazioni del menu ----------

void inserisciCliente(CRM& crm) {
    int id = leggiIntero("ID cliente: ");
    std::string nome = leggiTesto("Nome: ");
    std::string cognome = leggiTesto("Cognome: ");
    std::string cf = leggiTesto("Codice fiscale: ");
    std::string email = leggiTesto("Email: ");
    std::string telefono = leggiTesto("Telefono: ");
    if (crm.aggiungiCliente(Cliente(id, nome, cognome, cf, email, telefono))) {
        std::cout << "Cliente inserito.\n";
    }
}

void inserisciPolizza(CRM& crm) {
    int id = leggiIntero("ID polizza: ");
    int idCliente = leggiIntero("ID cliente: ");
    std::string tipo = leggiTesto("Tipo (auto/casa/vita): ");
    std::string inizio = leggiData("Data inizio (AAAA-MM-GG): ");
    std::string fine = leggiData("Data fine (AAAA-MM-GG): ");
    double premioBase = leggiImporto("Premio base annuo (euro): ");
    StatoPolizza stato = leggiStatoPolizza();

    std::unique_ptr<Polizza> polizza;
    if (tipo == "auto") {
        std::string targa = leggiTesto("Targa: ");
        polizza = std::make_unique<PolizzaAuto>(id, idCliente, inizio, fine, premioBase, stato, targa);
    } else if (tipo == "casa") {
        std::string indirizzo = leggiTesto("Indirizzo immobile: ");
        polizza = std::make_unique<PolizzaCasa>(id, idCliente, inizio, fine, premioBase, stato, indirizzo);
    } else if (tipo == "vita") {
        std::string beneficiario = leggiTesto("Beneficiario: ");
        polizza = std::make_unique<PolizzaVita>(id, idCliente, inizio, fine, premioBase, stato, beneficiario);
    } else {
        std::cout << "Errore: tipo non valido, usare auto, casa o vita.\n";
        return;
    }

    // Il premio va letto prima di spostare la proprieta' nel CRM.
    double premioCalcolato = polizza->calcolaPremio();
    if (crm.aggiungiPolizza(std::move(polizza))) {
        std::cout << "Polizza inserita. Premio annuo calcolato: "
                  << premioCalcolato << " euro.\n";
    }
}

void inserisciSinistro(CRM& crm) {
    int id = leggiIntero("ID sinistro: ");
    int idPolizza = leggiIntero("ID polizza: ");
    std::string data = leggiData("Data (AAAA-MM-GG): ");
    std::string descrizione = leggiTesto("Descrizione: ");
    double importo = leggiImporto("Importo richiesto (euro): ");
    StatoSinistro stato = leggiStatoSinistro();
    if (crm.aggiungiSinistro(Sinistro(id, idPolizza, data, descrizione, importo, stato))) {
        std::cout << "Sinistro inserito.\n";
    }
}

// Legge un nuovo valore per un campo: se l'utente lascia vuoto,
// viene mantenuto il valore attuale mostrato tra parentesi quadre.
std::string leggiValoreOpzionale(const std::string& campo, const std::string& attuale) {
    while (true) {
        std::string testo;
        std::cout << campo << " [" << attuale << "]: ";
        if (!std::getline(std::cin, testo)) terminaPerFineInput();
        testo = rimuoviSpazi(testo);
        if (testo.empty()) return attuale;
        if (testo.find(';') != std::string::npos) {
            std::cout << "Il carattere ';' non e' consentito (separatore CSV).\n";
            continue;
        }
        return testo;
    }
}

void modificaClienteDaMenu(CRM& crm) {
    int id = leggiIntero("ID del cliente da modificare: ");
    const Cliente* cliente = crm.trovaCliente(id);
    if (cliente == nullptr) {
        std::cout << "Nessun cliente con ID " << id << ".\n";
        return;
    }
    std::cout << "Dati attuali:\n";
    cliente->stampa();
    std::cout << "Inserisci i nuovi dati (invio per mantenere il valore attuale). "
                 "ID e codice fiscale non si modificano.\n";
    std::string nome = leggiValoreOpzionale("Nome", cliente->getNome());
    std::string cognome = leggiValoreOpzionale("Cognome", cliente->getCognome());
    std::string email = leggiValoreOpzionale("Email", cliente->getEmail());
    std::string telefono = leggiValoreOpzionale("Telefono", cliente->getTelefono());
    if (crm.modificaCliente(id, nome, cognome, email, telefono)) {
        std::cout << "Cliente aggiornato:\n";
        crm.trovaCliente(id)->stampa();
    } else {
        std::cout << "Nessun cliente con ID " << id << ".\n";
    }
}

void eliminaClienteDaMenu(CRM& crm) {
    int id = leggiIntero("ID del cliente da eliminare: ");
    const Cliente* cliente = crm.trovaCliente(id);
    if (cliente == nullptr) {
        std::cout << "Nessun cliente con ID " << id << ".\n";
        return;
    }
    std::cout << "Cliente da eliminare:\n";
    cliente->stampa();
    std::string conferma = leggiTesto("Confermi l'eliminazione? (s/n): ");
    if (conferma != "s" && conferma != "S") {
        std::cout << "Eliminazione annullata.\n";
        return;
    }
    int numeroPolizze = 0;
    int numeroAppuntamenti = 0;
    EsitoEliminazioneCliente esito = crm.eliminaCliente(id, numeroPolizze, numeroAppuntamenti);
    if (esito == EsitoEliminazioneCliente::Eliminato) {
        std::cout << "Cliente eliminato.\n";
    } else if (esito == EsitoEliminazioneCliente::HaPolizzeOAppuntamenti) {
        std::cout << "Impossibile eliminare il cliente: ha " << numeroPolizze
                  << " polizza/e e " << numeroAppuntamenti
                  << " appuntamento/i collegati. Vanno prima risolti.\n";
    } else {
        std::cout << "Nessun cliente con ID " << id << ".\n";
    }
}

void inserisciAppuntamento(CRM& crm) {
    int id = leggiIntero("ID appuntamento: ");
    int idCliente = leggiIntero("ID cliente: ");
    std::string data = leggiData("Data (AAAA-MM-GG): ");
    std::string ora = leggiOra("Ora (HH:MM): ");
    std::string descrizione = leggiTesto("Descrizione: ");
    if (crm.aggiungiAppuntamento(Appuntamento(id, idCliente, data, ora, descrizione)))
        std::cout << "Appuntamento inserito.\n";
}

void stampaMenu() {
    std::cout << "\n===== Assicurazioni Protetti e Sicuri - CRM =====\n";
    std::cout << " 1. Inserisci cliente\n";
    std::cout << " 2. Inserisci polizza\n";
    std::cout << " 3. Inserisci sinistro\n";
    std::cout << " 4. Elenco clienti\n";
    std::cout << " 5. Elenco polizze\n";
    std::cout << " 6. Elenco sinistri\n";
    std::cout << " 7. Cerca cliente per nome o cognome\n";
    std::cout << " 8. Polizze di un cliente\n";
    std::cout << " 9. Polizze per tipo\n";
    std::cout << "10. Polizze per stato\n";
    std::cout << "11. Polizze in scadenza entro una data\n";
    std::cout << "12. Sinistri per stato\n";
    std::cout << "13. Cambia stato polizza\n";
    std::cout << "14. Cambia stato sinistro\n";
    std::cout << "15. Report: clienti con polizze attive\n";
    std::cout << "16. Report: sinistri aperti\n";
    std::cout << "17. Report: totali\n";
    std::cout << "18. Esporta CSV (clienti, polizze, sinistri, appuntamenti)\n";
    std::cout << "19. Importa CSV (clienti, polizze, sinistri, appuntamenti)\n";
    std::cout << "20. Modifica cliente\n";
    std::cout << "21. Elimina cliente\n";
    std::cout << "22. Inserisci appuntamento\n";
    std::cout << "23. Elenco appuntamenti\n";
    std::cout << "24. Appuntamenti di un cliente\n";
    std::cout << " 0. Esci\n";
}

int main() {
    CRM crm;

    // Caricamento automatico dei dati salvati in precedenza.
    // Se un file manca o non e' leggibile si avvisa e si continua
    // con i dati gia' caricati, senza terminare il programma.
    if (crm.importaClienti("data/clienti.csv")) {
        std::cout << "Clienti caricati da data/clienti.csv.\n";
    } else {
        std::cout << "Avviso: impossibile aprire data/clienti.csv; "
                     "si continua senza i clienti salvati.\n";
    }
    if (crm.importaPolizze("data/polizze.csv")) {
        std::cout << "Polizze caricate da data/polizze.csv.\n";
    } else {
        std::cout << "Avviso: impossibile aprire data/polizze.csv; "
                     "si continua senza le polizze salvate.\n";
    }
    if (crm.importaSinistri("data/sinistri.csv")) {
        std::cout << "Sinistri caricati da data/sinistri.csv.\n";
    } else {
        std::cout << "Avviso: impossibile aprire data/sinistri.csv; "
                     "si continua senza i sinistri salvati.\n";
    }

    if (crm.importaAppuntamenti("data/appuntamenti.csv")) {
        std::cout << "Appuntamenti caricati da data/appuntamenti.csv.\n";
    } else {
        std::cout << "Avviso: impossibile aprire data/appuntamenti.csv; "
                     "si continua senza gli appuntamenti salvati.\n";
    }

    int scelta = -1;

    while (scelta != 0) {
        stampaMenu();
        scelta = leggiIntero("Scelta: ");
        std::cout << "\n";

        switch (scelta) {
            case 1: inserisciCliente(crm); break;
            case 2: inserisciPolizza(crm); break;
            case 3: inserisciSinistro(crm); break;
            case 4: crm.stampaClienti(); break;
            case 5: crm.stampaPolizze(); break;
            case 6: crm.stampaSinistri(); break;
            case 7: {
                std::string cognome = leggiTesto("Nome o cognome da cercare: ");
                crm.cercaClientePerNomeOCognome(cognome);
                break;
            }
            case 8: {
                int id = leggiIntero("ID cliente: ");
                crm.polizzeDiCliente(id);
                break;
            }
            case 9: {
                std::string tipo = leggiTesto("Tipo (auto/casa/vita): ");
                crm.polizzePerTipo(tipo);
                break;
            }
            case 10: crm.polizzePerStato(leggiStatoPolizza()); break;
            case 11: {
                std::string data = leggiData("Scadenza entro (AAAA-MM-GG): ");
                crm.polizzeInScadenzaEntro(data);
                break;
            }
            case 12: crm.sinistriPerStato(leggiStatoSinistro()); break;
            case 13: {
                int id = leggiIntero("ID polizza: ");
                crm.cambiaStatoPolizza(id, leggiStatoPolizza());
                break;
            }
            case 14: {
                int id = leggiIntero("ID sinistro: ");
                crm.cambiaStatoSinistro(id, leggiStatoSinistro());
                break;
            }
            case 15: crm.reportClientiConPolizzeAttive(); break;
            case 16: crm.reportSinistriAperti(); break;
            case 17: crm.reportTotali(); break;
            case 18:
                crm.esportaClienti("data/clienti.csv");
                crm.esportaPolizze("data/polizze.csv");
                crm.esportaSinistri("data/sinistri.csv");
                crm.esportaAppuntamenti("data/appuntamenti.csv");
                break;
            case 19:
                crm.importaClienti("data/clienti.csv");
                crm.importaPolizze("data/polizze.csv");
                crm.importaSinistri("data/sinistri.csv");
                crm.importaAppuntamenti("data/appuntamenti.csv");
                break;
            case 20:
                modificaClienteDaMenu(crm);
                break;
            case 21:
                eliminaClienteDaMenu(crm);
                break;
            case 22:
                inserisciAppuntamento(crm);
                break;
            case 23:
                crm.stampaAppuntamenti();
                break;
            case 24: {
                int idCliente = leggiIntero("ID cliente: ");
                crm.appuntamentiDiCliente(idCliente);
                break;
            }
            case 0: {
                // Salvataggio automatico prima di uscire.
                bool okClienti = crm.esportaClienti("data/clienti.csv");
                bool okPolizze = crm.esportaPolizze("data/polizze.csv");
                bool okSinistri = crm.esportaSinistri("data/sinistri.csv");
                bool okAppuntamenti = crm.esportaAppuntamenti("data/appuntamenti.csv");
                if (okClienti && okPolizze && okSinistri && okAppuntamenti) {
                    std::cout << "Dati salvati in data/clienti.csv, "
                                 "data/polizze.csv, data/sinistri.csv e data/appuntamenti.csv.\n";
                } else {
                    if (!okClienti)
                        std::cout << "Errore: impossibile salvare data/clienti.csv.\n";
                    if (!okPolizze)
                        std::cout << "Errore: impossibile salvare data/polizze.csv.\n";
                    if (!okSinistri)
                        std::cout << "Errore: impossibile salvare data/sinistri.csv.\n";
                    if (!okAppuntamenti)
                        std::cout << "Errore: impossibile salvare data/appuntamenti.csv.\n";
                }
                std::cout << "Arrivederci.\n";
                break;
            }
            default:
                std::cout << "Errore: scelta non valida, inserire un numero del menu.\n";
                break;
        }
    }

    return 0;
}
