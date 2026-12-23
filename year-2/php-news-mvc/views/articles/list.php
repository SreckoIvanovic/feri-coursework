<div class="container">
    <h3>Moje novice</h3>

    <?php if (count($articles) == 0) { ?>
        <p>Nimate še objavljenih novic.</p>
    <?php } ?>

    <?php foreach ($articles as $article) { ?>
        <div class="article border rounded p-3 mb-3">
            <h4><?php echo htmlspecialchars($article->title); ?></h4>
            <p><?php echo nl2br(htmlspecialchars($article->abstract)); ?></p>
            <p>
                Objavljeno:
                <?php echo date_format(date_create($article->date), 'd. m. Y \ob H:i:s'); ?>
            </p>

            <div class="d-flex gap-2">
                <a href="/articles/show?id=<?php echo $article->id; ?>" class="btn btn-primary">Preberi več</a>
                <a href="/articles/edit?id=<?php echo $article->id; ?>" class="btn btn-warning">Uredi</a>

                <form action="/articles/delete" method="POST" onsubmit="return confirm('Ali ste prepričani, da želite izbrisati novico?');">
                    <input type="hidden" name="id" value="<?php echo $article->id; ?>">
                    <button type="submit" class="btn btn-danger">Izbriši</button>
                </form>
            </div>
        </div>
    <?php } ?>
</div>