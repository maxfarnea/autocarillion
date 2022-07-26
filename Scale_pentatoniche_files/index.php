/*
    FasiAvanzamento.js
    Raccolta di funzioni correlate a [[Aiuto:Fasi di sviluppo]].
    Servono per visualizzare accanto al nome dei libri il rispettivo stato di avanzamento:
        0%, 25%, 50%, 75%, 100%
*/

// Variabili globali:
//     avzQueue:     la lista di pagina da processare
//     avzSymbols:  simboli degli stati di avanzamento

var avzQueue = [];
var avzSymbols = [];
avzSymbols['0'] = avzSymbols['00'] = '//upload.wikimedia.org/wikipedia/commons/8/8f/00%25.png';
avzSymbols['25'] = '//upload.wikimedia.org/wikipedia/commons/5/5b/25%25.png';
avzSymbols['50'] = '//upload.wikimedia.org/wikipedia/commons/3/3a/50%25.png';
avzSymbols['75'] = '//upload.wikimedia.org/wikipedia/commons/c/cd/75%25.png';
avzSymbols['100'] = '//upload.wikimedia.org/wikipedia/commons/6/64/100%25.png';
    
function avzGo()
{
    if(!avzQueue.length) return;
 
    // Fa 50 pagine alla volta con l'API, perché gli utenti anonimi non possono andare oltre.
    var queryUrl = '//it.wikibooks.org/w/api.php?' +
        'action=query&prop=categories&cllimit=max&format=json&titles=' +
        avzQueue.splice(0, 49).join('|');
 
    // Lancia la richiesta AJAX
    $.ajax({
        url: queryUrl,
        success: avzProcessAjax,
    });
}
 
function avzProcessAjax(txt)
{
    // Ha ottenuto l'elenco delle categorie delle pagine richieste.
    // Ora mette le icone degli avanzamenti al posto giusto.
 
    // Trova solo le categorie che mi interessano
    var avanzoregexp = /(?:Libri|Moduli) (\d+)%/;
    var pages = txt.query.pages;
    for(var p in pages)
    {
        var cats = pages[p].categories;
        for(var c in cats)
        {
            // C'è una categoria "(Libri|Moduli) xx%" ?
            var match = avanzoregexp.exec(cats[c].title);
            if(match) {
                // Trova la classe corrispondente a quel libro
                var cls = '.avz_' + pages[p].title.replace(/[^a-zA-Z0-9-_]/g, "");
                // Aggiunge il simbolo dell'avanzamento a tutte le istanze del libro
                $('<img/>',
                        {'src': avzSymbols[match[1]],
                        'alt': 'Avanzamento: ' + match[1] + '%'})
                    .appendTo(cls);     
            }
        }
    }
    avzGo(); // Ricorsivo, fa 50 pagine per volta
}

// Funzione principale
jQuery(document).ready(function()
{
    // Segnala sul tab "modulo" la fase di avanzamento del modulo visualizzato
    var cls = $('#textquality').attr('class');
    if(cls) {
        var newChild = $('<img/>',
                 {'src': avzSymbols[cls.replace('%', '')],
                 'alt': cls});
        $('#ca-nstab-main a').append('&nbsp;', newChild);
    }

    // Rende compatibili i ripiani fatti con DPL al sistema degli avanzamenti
     $('.avanzamenti a').each(function(){
        $('<span></span>')
            .addClass('avz_placeholder')
            .css('margin-left', '3px')
            .insertAfter(this)
            .text($(this).text());
    });

    // Trova dove mettere gli avanzamenti,
    // identifica ogni pagina con una classe apposita,
    // mette in lista le pagine da verificare
    // e lancia la richiesta.
    $('.avz_placeholder').each(function()
    {
            var page = $(this).text();
 
            // Identifica gli avanzamenti di ciascuna pagina
            $(this).removeClass('avz_placeholder')
                .addClass('avz_' + page.replace(/[^a-zA-Z0-9-_]/g, ""))
                .text('');
 
            // Mette la pagina in coda, se non lo è già
            if($.inArray(mw.util.wikiUrlencode(page), avzQueue) == -1)
                avzQueue.push(mw.util.wikiUrlencode(page));
    });
    
    // La lista è completa: parte con le richieste.
    avzGo();
});