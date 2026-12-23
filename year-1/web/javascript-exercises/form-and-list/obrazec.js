const form = document.getElementById("registracija");

form.addEventListener("submit", function (event) {
    event.preventDefault();

    const username = document.getElementById("username").value;
    const email = document.getElementById("email").value;
    const password = document.getElementById("password").value;
    const confirmPassword = document.getElementById("confirmPassword").value;
    const gender = document.querySelector('input[name="gender"]:checked');

    const errors = [];

    // Validacija korisničkog imena
    if (username.length < 3 || username.length > 20) {
        errors.push("Korisničko ime mora biti između 3 i 20 karaktera.");
    }

    // Validacija e-pošte
    const emailPattern = /^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$/;
    if (!emailPattern.test(email)) {
        errors.push("E-mail adresa nije validna.");
    }

    // Validacija lozinke
    const passwordPattern = /^(?=.*[a-z])(?=.*[A-Z])(?=.*\d).{6,}$/;
    if (!passwordPattern.test(password)) {
        errors.push("Lozinka mora imati najmanje 6 karaktera, malo i veliko slovo i broj.");
    }

    // Provera lozinki
    if (password !== confirmPassword) {
        errors.push("Lozinke se ne poklapaju.");
    }

    // Provera pola
    if (!gender) {
        errors.push("Morate izabrati pol.");
    }

    // Prikaz rezultata
    if (errors.length > 0) {
        alert(errors.join("\n"));
    } else {
        alert("Registracija uspešna!");
    }
});