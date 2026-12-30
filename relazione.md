# Relazione del progetto — CRM Assicurazioni "Protetti e Sicuri"

## Obiettivo

Realizzare un'applicazione di console in C++ che gestisca i dati essenziali di una piccola agenzia assicurativa: clienti, contratti (polizze) collegati ai clienti e appuntamenti con i clienti, con persistenza su file e un menu di console chiaro. Il progetto è organizzato in più file, con una classe per concetto e una classe `CRM` che coordina dati e operazioni.

## Scelte progettuali

### Classi

- `Cliente`: dati anagrafici e di contatto (ID, nome, cognome, codice fiscale, email, telefono). I campi sono privati e accessibili tramite getter; per la modifica sono stati aggiunti setter solo per nome, cognome, email e telefono, mentre ID e codice fiscale restano fissi.
- `Polizza`: classe astratta con i dati comuni (ID, cliente, date, premio base, stato) e tre metodi virtuali puri: `getTipo()`, `getDettaglio()` e `calcolaPremio()`. Le classi derivate `PolizzaAuto` (targa, premio +10%), `PolizzaCasa` (indirizzo, premio -5%) e `PolizzaVita` (beneficiario, premio +20%) realizzano ereditarietà e polimorfismo: il CRM tratta tutte le polizze tramite la classe base e ogni tipo calcola il proprio premio.
- `Appuntamento`: ID, cliente associato, data (`AAAA-MM-GG`), ora (`HH:MM`) e descrizione.
- `Sinistro`: funzionalità extra rispetto alla consegna (vedi sotto), con stato gestito tramite `enum class StatoSinistro`.
- `CRM`: contenitore e coordinatore. Conserva i dati, applica le regole di coerenza (ID univoci, riferimenti esistenti), offre ricerche, filtri, report e lettura/scrittura dei CSV.
- Gli stati di polizze e sinistri sono `enum class`, con funzioni di conversione da e verso le stringhe usate nei CSV e nel menu: così gli stati possibili sono un insieme chiuso e controllato.

### Strutture dati

I dati sono conservati in `std::vector`: `std::vector<Cliente>`, `std::vector<Sinistro>` e `std::vector<Appuntamento>` per i tipi "valore", e `std::vector<std::unique_ptr<Polizza>>` per le polizze. La scelta del `vector` è motivata dalle dimensioni ridotte dei dati e dall'uso prevalente di scansioni complete (elenchi, ricerche, report); le ricerche sono quindi lineari, semplici e adeguate a questa scala. Per le polizze serve un contenitore di puntatori alla classe base, perché gli oggetti sono di tipi derivati diversi e devono mantenere il comportamento polimorfico senza slicing.

### Gestione della memoria

Le polizze sono possedute da `std::unique_ptr<Polizza>`: ogni `unique_ptr` è il proprietario unico della polizza e la libera automaticamente quando viene distrutto o rimosso dal vettore. Le polizze vengono create con `std::make_unique` e la proprietà viene trasferita al CRM con `std::move` in `aggiungiPolizza(std::unique_ptr<Polizza>)`; se la validazione fallisce, l'oggetto viene distrutto automaticamente senza perdite di memoria. Nel progetto non ci sono `new`/`delete` manuali e il CRM non ha bisogno di un distruttore scritto a mano.

### Persistenza

I dati sono salvati in quattro file CSV nella cartella `data/` (`clienti.csv`, `polizze.csv`, `sinistri.csv`, `appuntamenti.csv`), con separatore `;` e riga di intestazione. All'avvio il programma li carica automaticamente nell'ordine clienti, polizze, sinistri, appuntamenti (così i riferimenti esistono già quando servono); all'uscita con l'opzione `0` li salva automaticamente. Le opzioni di menu 18 e 19 permettono comunque esportazione e importazione manuali durante la sessione.

## Funzionalità implementate

- **CRUD completo dei clienti**: inserimento con tutti i dati, modifica (con possibilità di lasciare vuoto un campo per mantenerlo), eliminazione con conferma, elenco, ricerca per nome o cognome senza distinguere maiuscole e minuscole. L'eliminazione viene rifiutata, indicando quanti sono, se il cliente ha polizze o appuntamenti collegati, per non lasciare dati orfani.
- **Contratti/polizze collegati a un cliente**: inserimento dei tre tipi con calcolo polimorfico del premio, elenco, polizze di un cliente, filtri per tipo e per stato, polizze in scadenza entro una data, cambio di stato.
- **Appuntamenti**: inserimento con data, ora, descrizione e cliente associato, elenco completo e appuntamenti di un cliente.
- **Persistenza automatica** su CSV, come descritto sopra, con dati di esempio già presenti in `data/`.
- **Menu di console** con 24 opzioni numerate più l'uscita con `0`.
- **Robustezza**: l'input di testo viene ripulito dagli spazi iniziali/finali e rifiuta campi vuoti o contenenti `;` (il separatore CSV); le date devono essere reali di calendario (formato `AAAA-MM-GG`, giorni per mese e anni bisestili) e le ore valide (`HH:MM`); la fine dell'input (EOF) chiude il programma con un messaggio invece di entrare in ciclo infinito; durante l'importazione CSV le righe con campi errati, valori numerici non validi, tipo sconosciuto o stato non valido vengono segnalate e ignorate senza terminare il programma; l'esportazione verifica che la scrittura sia riuscita.
- **Funzionalità extra** (non richieste dalla consegna, mantenute perché già presenti e coerenti con il dominio): gestione dei sinistri collegati alle polizze e tre report (clienti con polizze attive, sinistri aperti, totali di premi e importi richiesti).

## Risposta alle osservazioni del tutor sulla prima consegna

La prima versione non è stata superata. Le osservazioni ricevute e le correzioni applicate sono state:

- *Mancavano modifica ed eliminazione dei clienti* → aggiunte le opzioni di menu 20 e 21, con le regole di coerenza descritte sopra.
- *La ricerca era solo per cognome e distingueva maiuscole e minuscole* → la ricerca ora confronta nome o cognome in modo insensibile alle maiuscole.
- *Mancavano gli appuntamenti* → aggiunta la classe `Appuntamento` con persistenza CSV e opzioni di menu 22, 23 e 24.
- *Il caricamento era manuale (opzione 19) e si rischiava di sovrascrivere i file esportando senza aver importato* → caricamento automatico all'avvio e salvataggio automatico all'uscita.
- *Sinistri e report non erano richiesti* → sono rimasti come funzionalità extra, presentati come tali, senza sostituire le parti richieste.
- *Memoria gestita con `new`/`delete` manuali* → polizze possedute da `std::unique_ptr`, creati con `std::make_unique`.
- *CSV fragile e validazione debole* → righe CSV non valide segnalate e ignorate, rifiuto di `;` e di testi vuoti o di soli spazi, date e ore validate, gestione della fine dell'input.
- *Consiglio di trasformare la consegna in una checklist e provare ogni punto dal menu* → il file `CHECKLIST.md` raccoglie requisiti, osservazioni e piano di correzione per blocchi, ed è stato aggiornato man mano che ogni blocco veniva completato e provato.

## Istruzioni per compilare ed eseguire

Dalla cartella principale del progetto:

```bash
g++ -std=c++17 -Wall -Wextra -o crm main.cpp Cliente.cpp Polizza.cpp Sinistro.cpp Appuntamento.cpp CRM.cpp
./crm
```

Il programma va eseguito dalla cartella principale, perché i CSV sono cercati in `data/` con percorsi relativi. I dati di esempio vengono caricati automaticamente all'avvio e salvati automaticamente all'uscita con l'opzione `0`.

## Limitazioni note

- I percorsi dei CSV sono fissi e relativi: eseguendo il programma da un'altra cartella, i file non vengono trovati (il programma avvisa e continua con i dati caricati).
- Il formato CSV non prevede virgolette o escape: per questo i campi di testo non possono contenere `;`, che viene rifiutato in inserimento e in modifica.
- Le ricerche sono lineari e non esiste un indice per ID: adeguato per i volumi di questo progetto, non per grandi quantità di dati.
- Date e ore sono stringhe validate nel formato, ma non esiste un tipo data dedicato né controlli di coerenza temporale (ad esempio un appuntamento nel passato viene accettato).
- Non è possibile modificare o eliminare polizze, sinistri e appuntamenti dopo l'inserimento (per le polizze e i sinistri è previsto solo il cambio di stato).
- L'uscita per fine dell'input (EOF) chiude il programma senza il salvataggio automatico finale.

## Sviluppi futuri

- Modifica ed eliminazione anche per polizze, sinistri e appuntamenti, con le stesse regole di coerenza usate per i clienti.
- Un tipo data/ora dedicato e controlli di coerenza (scadenze, sovrapposizioni di appuntamenti).
- Ricerca parziale (sottostringa) oltre a quella esatta per nome o cognome.
- Salvataggio anche in caso di chiusura per fine dell'input e copia di sicurezza dei CSV prima della sovrascrittura.
- Eventuale interfaccia grafica o esportazione dei report su file.
