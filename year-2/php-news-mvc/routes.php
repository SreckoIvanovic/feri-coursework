<?php
/*
  Usmerjevalnik (router) skrbi za obravnavo HTTP zahtev. Glede na zahtevo, 
  pokliče ustrezno akcijo v zahtevanem controllerju.
*/

// Funkcija, ki kliče kontrolerje in hkrati vključuje njihovo kodo in kodo modela
function call($controller, $action)
{
  // Vključimo kodo controllerja in modela (pazimo na poimenovanje datotek)
  require_once('controllers/' . $controller . '_controller.php');
  if (file_exists('models/' . $controller . '.php')) {
    include_once('models/' . $controller . '.php');
  }

  // Ustvarimo kontroler
  $o = $controller . "_controller";
  $controller = new $o;

  // Pokličemo akcijo na kontrolerju
  $controller->{$action}();
}

// Seznam vseh dovoljenih controllerjev in njihovih akcij
$controllers = array(
  'pages' => ['error'],
  'users' => ['create', 'store'],
  'auth' => ['login', 'authenticate'],
  'articles' => ['index', 'show']
);

// Če je prijavljen, mu dovolimo še urejanje profila, odjavo in objavo novic
if (isset($_SESSION["USER_ID"])) {
  $controllers['users'] = array_merge($controllers['users'], [
  'edit',
  'update',
  'changePassword',
  'updatePassword'
]);
  $controllers['auth'] = array_merge($controllers['auth'], ['logout']);
  $controllers['articles'] = array_merge($controllers['articles'], [
    'create',
    'store',
    'list',
    'edit',
    'update',
    'delete'
  ]);
}

// Preverimo, če zahteva kliče controller in akcijo iz zgornjega seznama
if (
  array_key_exists($controller, $controllers)
  && in_array($action, $controllers[$controller])
) {
  call($controller, $action);
} else {
  call('pages', 'error');
}