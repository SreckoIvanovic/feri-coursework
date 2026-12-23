$(document).ready(function() {
    // Inicijalizacija brojača zadataka
    let taskCount = 0;

    // Dodavanje nove kategorije
    $('#addCategory').click(function() {
        // Preuzimanje unetog naziva kategorije i uklanjanje suvišnih razmaka
        const newCategory = $('#categoryInput').val().trim();
        // Ako je unet naziv kategorije, dodaje se u listu kategorija
        if (newCategory) {
            $('#categories').append(`<li>${newCategory}</li>`); // Dodavanje kategorije u <ul>
            $('#categoryInput').val(''); // Prazni unos za sledeću kategoriju
        }
    });

    // Selektovanje (označavanje) kategorije
    $(document).on('click', '#categories li', function() {
        // Uklanja klasu "active" sa svih kategorija
        $('#categories li').removeClass('active');
        // Postavlja klasu "active" na trenutno selektovanu kategoriju
        $(this).addClass('active');
    });

    // Brisanje selektovane kategorije
    $('#deleteCategory').click(function() {
        // Uklanja kategoriju koja ima klasu "active"
        $('#categories li.active').remove();
    });

    // Dodavanje novog zadatka
    $('#addTask').click(function() {
        // Preuzimanje unetog opisa zadatka i selektovane kategorije
        const taskDescription = $('#taskInput').val().trim(); // Opis zadatka
        const selectedCategory = $('#categories li.active').text(); // Naziv aktivne kategorije
        const currentDate = new Date().toISOString(); // Trenutni datum u ISO formatu
        // Provera da li su uneti podaci validni
        if (taskDescription && selectedCategory) {
            taskCount++; // Uvećava brojač zadataka
            // Dodavanje novog reda u tabelu sa zadacima
            $('#tasks tbody').append(`
                <tr>
                    <td>${taskCount}</td> <!-- Broj zadatka -->
                    <td>${taskDescription}</td> <!-- Opis zadatka -->
                    <td>${selectedCategory}</td> <!-- Kategorija zadatka -->
                    <td>${currentDate}</td> <!-- Datum kreiranja -->
                </tr>
            `);
            $('#taskInput').val(''); // Prazni unos za sledeći zadatak
        } else {
            // Upozorenje ako nisu uneti svi potrebni podaci
            alert('Morate uneti opis zadatka i izabrati kategoriju!');
        }
    });

    // Selektovanje zadatka klikom na red u tabeli
    $(document).on('click', '#tasks tbody tr', function() {
        // Dodaje ili uklanja klasu "selected" kako bi označio red
        $(this).toggleClass('selected');
    });

    // Brisanje selektovanih zadataka
    $('#deleteTask').click(function() {
        // Uklanja sve redove u tabeli koji imaju klasu "selected"
        $('#tasks tbody tr.selected').remove();
    });
});