<?php
// Uključivanje baze
include 'baza.php';
?>

<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Vesti</title>
</head>
<body>
    <header>
        <h1>Dobrodošli na našu stranicu sa vestima</h1>
        <a href="prijava.php"><button>Prijava</button></a>
    </header>

    <main>
        <?php if (!empty($novice)): ?>
            <h2>Lista vesti</h2>
            <ul>
                <?php foreach ($novice as $novica): ?>
                    <li>
                        <h3><?= htmlspecialchars($novica->naslov) ?></h3>
                        <p><strong>Autor:</strong> <?= htmlspecialchars($novica->avtor) ?></p>
                        <p><strong>Datum:</strong> <?= htmlspecialchars($novica->datum) ?></p>
                        <p><?= $novica->povzetek ?></p>
                        <a href="novica.php?id=<?= $novica->id ?>"><button>Pročitaj više</button></a>
                    </li>
                <?php endforeach; ?>
            </ul>
        <?php else: ?>
            <p>Trenutno nema dostupnih vesti.</p>
        <?php endif; ?>
    </main>
</body>
</html>
