<div class="container">
    <h3>Seznam novic</h3>

    <?php if (count($articles) == 0) { ?>
        <p>Trenutno ni objavljenih novic.</p>
    <?php } ?>

    <?php foreach ($articles as $article) { ?>
        <div class="article border rounded p-3 mb-3">
            <h4><?php echo htmlspecialchars($article->title); ?></h4>
            <p><?php echo nl2br(htmlspecialchars($article->abstract)); ?></p>
            <p>
                Objavil: <?php echo htmlspecialchars($article->user->username); ?>,
                <?php echo date_format(date_create($article->date), 'd. m. Y \ob H:i:s'); ?>
            </p>
            <a href="/articles/show?id=<?php echo $article->id; ?>" class="btn btn-primary">Preberi več</a>
        </div>
    <?php } ?>
</div>