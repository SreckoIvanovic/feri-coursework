// Funkcija za kreiranje liste boja
function kreirajListuBoja() {
    // Unos početnih RGB komponenti i broja elemenata liste
    let r = parseInt(prompt("Unesite početnu crvenu komponentu (0-255):")); // Unos crvene komponente
    let g = parseInt(prompt("Unesite početnu zelenu komponentu (0-255):")); // Unos zelene komponente
    let b = parseInt(prompt("Unesite početnu plavu komponentu (0-255):")); // Unos plave komponente
    let brojElemenata = parseInt(prompt("Unesite broj elemenata u listi:")); // Unos broja elemenata u listi

    // Validacija unosa (provera da li su svi unosi validni brojevi i da je broj elemenata > 1)
    if (isNaN(r) || isNaN(g) || isNaN(b) || isNaN(brojElemenata) || brojElemenata <= 1) {
        alert("Uneti podaci nisu validni!"); // Prikazuje poruku o grešci
        return; // Prekida funkciju ako je unos nevalidan
    }

    // Kreiranje neuređene liste (HTML <ul> element)
    let lista = document.createElement("ul");

    // Petlja za generisanje boja i dodavanje stavki u listu
    for (let i = 0; i < brojElemenata; i++) {
        // Izračunavanje novih RGB vrednosti koje postepeno prelaze ka crnoj (0,0,0)
        let newR = Math.round(r + (i * (0 - r)) / (brojElemenata - 1)); // Interpolacija crvene komponente
        let newG = Math.round(g + (i * (0 - g)) / (brojElemenata - 1)); // Interpolacija zelene komponente
        let newB = Math.round(b + (i * (0 - b)) / (brojElemenata - 1)); // Interpolacija plave komponente

        // Kreiranje nove stavke u listi (HTML <li> element)
        let stavka = document.createElement("li");
        stavka.textContent = `${newR}, ${newG}, ${newB}`; // Postavljanje teksta stavke na RGB vrednosti
        stavka.style.backgroundColor = `rgb(${newR}, ${newG}, ${newB})`; // Postavljanje pozadinske boje na generisanu RGB vrednost
        stavka.style.color = `rgb(${255 - newR}, ${255 - newG}, ${255 - newB})`; // Postavljanje teksta u komplementarnoj boji za bolju vidljivost

        // Dodavanje događaja klik na stavku
        stavka.addEventListener("click", () => {
            // Resetovanje border-a svih stavki
            document.querySelectorAll("li").forEach(el => el.style.border = "");
            // Postavljanje crvenog okvira na kliknutu stavku
            stavka.style.border = "2px solid red";
        });

        // Dodavanje stavke u listu
        lista.appendChild(stavka);
    }

    // Dodavanje cele liste u telo stranice
    document.body.appendChild(lista);
}

// Poziv funkcije za kreiranje liste boja
kreirajListuBoja();