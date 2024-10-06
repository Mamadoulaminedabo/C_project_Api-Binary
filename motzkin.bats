#!/usr/bin/env bats

# Test cas valide : Entrée 'urudd'
@test "Entrée valide 1: 'urudd'" {
    run bash -c "./motzkin urudd > urudd.svg"
    [ "$status" -eq 0 ]
    [ -s urudd.svg ] # Vérifie que le fichier SVG a été généré et n'est pas vide
}

# Test cas valide : Entrée 'uuuuddddrr'
@test "Entrée valide 2: 'uuuuddddrr'" {
    run bash -c "./motzkin uuuuddddrr > uuuuddddrr.svg"
    [ "$status" -eq 0 ]
    [ -s uuuuddddrr.svg ]
}

# Test erreur : Aucun argument fourni
@test "Erreur 1: Aucun argument fourni" {
    run ./motzkin
    [ "$status" -ne 0 ]
    [ "${lines[0]}" = "error: wrong number of arguments" ]
}

# Test erreur : Caractère invalide dans l'entrée
@test "Erreur 2: Caractère invalide dans l'entrée" {
    run ./motzkin uad
    [ "$status" -ne 0 ]
    [ "${lines[0]}" = "error: unrecognized step 'a'" ]
}

# Test erreur : Le chemin passe sous l'axe horizontal
@test "Erreur 3: Le chemin passe sous l'axe horizontal" {
    run ./motzkin udd
    [ "$status" -ne 0 ]
    [ "${lines[0]}" = "error: the path cannot go below the horizontal axis" ]
}

# Test erreur : Le chemin ne se termine pas sur l'axe horizontal
@test "Erreur 4: Le chemin ne se termine pas sur l'axe horizontal" {
    run ./motzkin uur
    [ "$status" -ne 0 ]
    [ "${lines[0]}" = "error: the path cannot end above the horizontal axis" ]
}

# Test erreur : Chemin trop long (largeur supérieure à 40)
@test "Erreur 5: Chemin trop long (largeur supérieure à 40)" {
    input=$(printf 'u%.0s' {1..41}) # Génère une chaîne de 41 'u'
    run ./motzkin "$input"
    [ "$status" -ne 0 ]
    [ "${lines[0]}" = "error: the path cannot be wider than 40" ]
}

# Nettoyage des fichiers générés après les tests
teardown() {
    rm -f urudd.svg uuuuddddrr.svg
}
