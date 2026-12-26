# Relazione — CRM Assicurazioni Protetti e Sicuri

Progetto del corso "Programmazione ad alte prestazioni con C++"
(Master AI Engineering, ProfessionAI).

## Obiettivo

Applicazione di console in C++ per gestire clienti, polizze e sinistri di
una compagnia assicurativa ficticia, con menu testuale, controlli di input
e salvataggio/caricamento su file CSV.

## Classi

- **`Cliente`** — ID, nome, cognome, codice fiscale, email, telefono.
  Dati privati con metodi di accesso (incapsulamento).
- **`Polizza`** — classe base **astratta**: ID, cliente collegato, date di
  inizio e fine, premio base, stato (attiva, scaduta, sospesa). Dichiara le
  funzioni virtuali pure `getTipo()`, `getDettaglio()` e `calcolaPremio()`.
- **`PolizzaAuto`, `PolizzaCasa`, `PolizzaVita`** — classi derivate da
  `Polizza` (ereditarieta'). Ognuna aggiunge un dato proprio (targa,
  indirizzo dell'immobile, beneficiario) e calcola il premio annuo in modo
  diverso: auto +10%, casa -5%, vita +20% rispetto al premio base.
- **`Sinistro`** — ID, polizza collegata, data, descrizione, importo
  richiesto, stato (aperto, in valutazione, approvato, rifiutato, chiuso).
- **`CRM`** — il gestore: contiene le collezioni di clienti, polizze e
  sinistri e realizza inserimento con controlli, ricerche e filtri,
  cambio di stato, report e import/export CSV.

Gli stati sono rappresentati con `enum class` e convertiti in testo per il
menu e per i file CSV.

## Decisioni di progettazione

- **Polimorfismo per le polizze.** Le polizze sono conservate come puntatori
  alla classe base (`std::vector<Polizza*>`), creati con `new` e liberati
  con `delete` nel distruttore del `CRM`. Cosi' la stessa collezione
  contiene i tre tipi e la chiamata `calcolaPremio()` esegue la versione
  corretta per ogni oggetto. Il distruttore della base e' virtuale.
- **Controlli di coerenza.** L'inserimento rifiuta ID duplicati, polizze per
  clienti inesistenti e sinistri per polizze inesistenti, con messaggi di
  errore chiari.
- **Input controllato.** Numeri, importi, testi vuoti e formato data sono
  verificati; in caso di errore il programma chiede di nuovo il valore.
- **Date come stringhe `AAAA-MM-GG`.** Con questo formato il confronto tra
  stringhe equivale al confronto tra date, quindi la ricerca delle polizze
  in scadenza entro una data e' un semplice confronto.
- **CSV con separatore `;` e intestazione.** Il punto e virgola evita che le
  virgole nelle descrizioni e negli indirizzi rompano le colonne. Import ed
  export sono disponibili per clienti, polizze e sinistri; le righe non
  valide vengono segnalate e ignorate.
- **Organizzazione in file.** Una coppia `.h`/`.cpp` per classe, piu'
  `main.cpp` per il menu: nessun file unico gigante.

## Funzionalita' realizzate

1. Inserimento di clienti, polizze e sinistri con controllo di ID unico e
   di coerenza dei collegamenti.
2. Ricerca per cognome; filtri delle polizze per cliente, tipo, stato e
   scadenza; filtro dei sinistri per stato.
3. Modifica dello stato di polizze e sinistri.
4. Report: clienti con polizze attive, polizze in scadenza, sinistri aperti
   o in valutazione, totali (premi annui attivi, importi richiesti).
5. Export e import CSV di clienti, polizze e sinistri, con intestazione e
   separatore consistente.

## Limiti

- I dati vivono in memoria: senza export CSV, alla chiusura si perdono.
  Non c'e' un database.
- La validazione delle date controlla solo il formato, non l'esistenza
  reale del giorno (es. `2026-02-30` verrebbe accettata).
- I campi CSV non possono contenere il separatore `;` e non e' gestito
  l'escape con virgolette.
- Le ricerche sono lineari sulle collezioni: adeguate per le dimensioni di
  un esercizio, non per grandi volumi di dati.
- Non e' prevista la cancellazione di clienti, polizze o sinistri, ne' la
  modifica dei dati diversi dallo stato.
- Il calcolo del premio usa percentuali fisse di esempio, non regole
  assicurative reali.
