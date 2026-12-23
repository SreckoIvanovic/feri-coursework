<div class="container">
    <h3 class="mb-3">Spremeni geslo</h3>

    <form action="/users/updatePassword" method="POST">

        <div class="mb-3">
            <label class="form-label">Staro geslo</label>
            <input type="password" class="form-control" name="old_password">
        </div>

        <div class="mb-3">
            <label class="form-label">Novo geslo</label>
            <input type="password" class="form-control" name="new_password">
        </div>

        <div class="mb-3">
            <label class="form-label">Ponovi novo geslo</label>
            <input type="password" class="form-control" name="repeat_new_password">
        </div>

        <button type="submit" class="btn btn-primary">Spremeni geslo</button>
        <a href="/users/edit" class="btn btn-secondary">Nazaj</a>

    </form>

    <?php if(!empty($error)){ ?>
        <div class="text-danger mt-3"><?php echo $error; ?></div>
    <?php } ?>

    <?php if(!empty($success)){ ?>
        <div class="text-success mt-3"><?php echo $success; ?></div>
    <?php } ?>

</div>