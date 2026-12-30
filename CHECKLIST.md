# Checklist di correzione — CRM Assicurazioni C++

Correzione per la riconsegna del progetto CRM C++ di ProfessionAI.

## Consegna

- CRUD dei clienti completo:
  - [x] Inserire un cliente con i suoi dati
  - [x] Modificare un cliente esistente
  - [x] Eliminare un cliente
  - [x] Elencare i clienti
  - [x] Cercare clienti per cognome (funzionamento attuale)
  - [x] Cercare clienti per nome o cognome senza distinguere maiuscole e minuscole
- [x] Contratti/polizze collegati a un cliente
- [x] Appuntamenti con data, ora, descrizione e cliente associato
- Persistenza su file:
  - [x] Salvare e caricare i dati su file CSV
  - [x] Ricaricare automaticamente i dati all'avvio del programma (blocco 1)
  - [x] Salvare automaticamente i dati all'uscita dal programma (blocco 1)
- [x] Menu di console chiaro, con opzioni numerate
- [x] Uso adeguato e motivato della STL (`std::vector`, `std::string`, stream di file, ecc.)
- [x] OOP con incapsulamento, ereditarietà e polimorfismo
- Memoria corretta:
  - [x] Usare preferibilmente gli smart pointer (`std::unique_ptr`) invece di `new`/`delete` manuali
- [x] Gestione robusta degli errori di input e di file
- Consegne:
  - [x] Codice organizzato in più file `.h`/`.cpp`
  - [x] Dati di esempio in `data/`
  - [x] Relazione del progetto
  - [x] Aggiornare la relazione con le decisioni, le funzionalità, le istruzioni e i limiti della versione corretta

## Osservazioni del tutor (27/12/2026, Non superato)

- Manca la possibilità di modificare ed eliminare i clienti: il CRUD è incompleto.
- La ricerca dei clienti è solo per cognome e distingue maiuscole e minuscole; la consegna chiede di cercare per nome o cognome.
- Mancano gli appuntamenti richiesti dalla consegna.
- Il caricamento dei dati è manuale con l'opzione 19 invece che automatico all'avvio; inoltre, esportare senza aver prima importato può sovrascrivere i file CSV con dati vuoti o incompleti.
- I sinistri e i report non erano richiesti dalla consegna: sono extra che non compensano ciò che manca.
- La memoria delle polizze è gestita con `new`/`delete` a mano invece che con `std::unique_ptr`.
- Il CSV è fragile: un ID non numerico termina il programma e un punto e virgola dentro un nome rompe le colonne.
- La validazione dell'input è debole: vengono accettati un nome composto solo da spazi e date non valide, e se l'input viene chiuso il programma può entrare in un ciclo infinito.
- Consiglio del tutor: trasformare la consegna in una checklist e provare ogni punto dal menu prima della riconsegna.

## Piano per blocchi

- [x] Blocco 1 — Persistenza automatica: caricare i CSV all'avvio e salvarli all'uscita. **Completato.**
- [x] Blocco 2 — CRUD completo dei clienti: modificare, eliminare e ricerca per nome o cognome senza distinguere maiuscole e minuscole. **Completato.**
- [x] Blocco 3 — Appuntamento: nuova classe e gestione degli appuntamenti collegati a un cliente. **Completato.**
- [x] Blocco 4 — Robustezza: validazione di input, date e CSV (errori senza terminare il programma). **Completato.**
- [x] Blocco 5 — `std::unique_ptr`: sostituire la gestione manuale della memoria delle polizze. **Completato.**
- [x] Blocco 6 — Chiusura: aggiornare README e relazione, compilare senza warning e provare la checklist completa dal menu. **Completato.**
