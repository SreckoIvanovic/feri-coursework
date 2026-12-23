<div class="container">
    <h3 class="mb-3">Objavi novico</h3>

    <form action="/articles/store" method="POST">
        <div class="mb-3">
            <label for="title" class="form-label">Naslov</label>
            <input type="text" class="form-control" id="title" name="title" value="<?php echo isset($_POST["title"]) ? htmlspecialchars($_POST["title"]) : ""; ?>">
        </div>

        <div class="mb-3">
            <label for="abstract" class="form-label">Povzetek</label>
            <textarea class="form-control" id="abstract" name="abstract" rows="3"><?php echo isset($_POST["abstract"]) ? htmlspecialchars($_POST["abstract"]) : ""; ?></textarea>
        </div>

        <div class="mb-3">
            <label for="text" class="form-label">Besedilo</label>
            <textarea class="form-control" id="text" name="text" rows="8"><?php echo isset($_POST["text"]) ? htmlspecialchars($_POST["text"]) : ""; ?></textarea>
        </div>

        <button type="submit" class="btn btn-primary">Objavi</button>
        <a href="/articles/list" class="btn btn-secondary">Prekliči</a>
        <label class="text-danger ms-3"><?php echo $error; ?></label>
    </form>
</div>