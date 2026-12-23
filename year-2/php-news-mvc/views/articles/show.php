<div class="container">
    <h3>Novica</h3>

    <div class="article border rounded p-3 mb-3">
        <h4><?php echo htmlspecialchars($article->title); ?></h4>
        <p><b>Povzetek:</b> <?php echo nl2br(htmlspecialchars($article->abstract)); ?></p>
        <p><?php echo nl2br(htmlspecialchars($article->text)); ?></p>
        <p>
            Objavil: <?php echo htmlspecialchars($article->user->username); ?>,
            <?php echo date_format(date_create($article->date), 'd. m. Y \ob H:i:s'); ?>
        </p>
        <a href="/" class="btn btn-secondary">Nazaj</a>
    </div>
</div>