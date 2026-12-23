<?php
// Uključivanje baze
include 'baza.php';

// Dohvatanje ID-ja iz GET parametra
$id = isset($_GET['id']) ? intval($_GET['id']) : null;
$novica = null;

// Pronalaženje vesti sa odgovarajućim ID-jem
if ($id !== null) {
    foreach ($novice as $n) {
        if ($n->id === $id) {
            $novica = $n;
            break;
        }
    }
}
?>

<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Detalji vesti</title>
</head>
<body>
    <header>
        <h1>Detalji vesti</h1>
        <a href="index.php"><button>Početna stranica</button></a>
    </header>

    <main>
        <?php if ($novica): ?>
            <h2><?= htmlspecialchars($novica->naslov) ?></h2>
            <p><strong>Autor:</strong> <?= htmlspecialchars($novica->avtor) ?></p>
            <p><strong>Datum:</strong> <?= htmlspecialchars($novica->datum) ?></p>
            <p><strong>Sažetak:</strong> <?= $novica->povzetek ?></p>
            <p><strong>Sadržaj:</strong> <?= $novica->vsebina ?></p>
        <?php else: ?>
            <p>Vest sa ID-jem <?= htmlspecialchars($id) ?> nije pronađena.</p>
        <?php endif; ?>
    </main>
</body>
</html>
