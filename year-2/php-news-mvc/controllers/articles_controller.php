<?php
/*
    Controller za novice. Vključuje naslednje standardne akcije:
        index: izpiše vse novice
        show: izpiše posamezno novico
        list: izpiše novice prijavljenega uporabnika
        create: izpiše obrazec za vstavljanje novice
        store: vstavi novico v bazo
        edit: izpiše vmesnik za urejanje novice
        update: posodobi novico v bazi
        delete: izbriše novico iz baze
*/

class articles_controller
{
    public function index()
    {
        $articles = Article::all();
        require_once('views/articles/index.php');
    }

    public function show()
    {
        if (!isset($_GET['id'])) {
            return call('pages', 'error');
        }

        $article = Article::find($_GET['id']);

        if ($article == null) {
            return call('pages', 'error');
        }

        require_once('views/articles/show.php');
    }

    public function list()
    {
        if (!isset($_SESSION["USER_ID"])) {
            header("Location: /auth/login");
            die();
        }

        $articles = Article::allByUser($_SESSION["USER_ID"]);
        require_once('views/articles/list.php');
    }

    public function create()
    {
        if (!isset($_SESSION["USER_ID"])) {
            header("Location: /auth/login");
            die();
        }

        $error = "";
        if (isset($_GET["error"])) {
            switch ($_GET["error"]) {
                case 1:
                    $error = "Izpolnite vsa polja.";
                    break;
                default:
                    $error = "Prišlo je do napake pri objavi novice.";
                    break;
            }
        }

        require_once('views/articles/create.php');
    }

    public function store()
    {
        if (!isset($_SESSION["USER_ID"])) {
            header("Location: /auth/login");
            die();
        }

        if (empty($_POST["title"]) || empty($_POST["abstract"]) || empty($_POST["text"])) {
            header("Location: /articles/create?error=1");
            die();
        }

        if (Article::create($_POST["title"], $_POST["abstract"], $_POST["text"], $_SESSION["USER_ID"])) {
            header("Location: /articles/list");
            die();
        } else {
            header("Location: /articles/create?error=2");
            die();
        }
    }

    public function edit()
    {
        if (!isset($_SESSION["USER_ID"])) {
            header("Location: /auth/login");
            die();
        }

        if (!isset($_GET["id"])) {
            call('pages', 'error');
            die();
        }

        $article = Article::find($_GET["id"]);

        if ($article == null || $article->user->id != $_SESSION["USER_ID"]) {
            call('pages', 'error');
            die();
        }

        $error = "";
        if (isset($_GET["error"])) {
            switch ($_GET["error"]) {
                case 1:
                    $error = "Izpolnite vsa polja.";
                    break;
                default:
                    $error = "Prišlo je do napake pri urejanju novice.";
                    break;
            }
        }

        require_once('views/articles/edit.php');
    }

    public function update()
    {
        if (!isset($_SESSION["USER_ID"])) {
            header("Location: /auth/login");
            die();
        }

        if (!isset($_POST["id"])) {
            call('pages', 'error');
            die();
        }

        $article = Article::find($_POST["id"]);

        if ($article == null || $article->user->id != $_SESSION["USER_ID"]) {
            call('pages', 'error');
            die();
        }

        if (empty($_POST["title"]) || empty($_POST["abstract"]) || empty($_POST["text"])) {
            header("Location: /articles/edit?id=" . $article->id . "&error=1");
            die();
        }

        if ($article->update($_POST["title"], $_POST["abstract"], $_POST["text"])) {
            header("Location: /articles/list");
            die();
        } else {
            header("Location: /articles/edit?id=" . $article->id . "&error=2");
            die();
        }
    }

    public function delete()
    {
        if (!isset($_SESSION["USER_ID"])) {
            header("Location: /auth/login");
            die();
        }

        if (!isset($_POST["id"])) {
            call('pages', 'error');
            die();
        }

        $article = Article::find($_POST["id"]);

        if ($article == null || $article->user->id != $_SESSION["USER_ID"]) {
            call('pages', 'error');
            die();
        }

        $article->delete();
        header("Location: /articles/list");
        die();
    }
}