setup() {
    load './bats/bats-support/load'  
    load './bats/bats-assert/load'
}

@test "entrée vide" {
    run bash -c "echo '' | ./mystery"   # Exécute le programme avec une entrée vide
    assert_success                      # Vérifie que le programme s'est terminé avec succès (code de sortie 0)
    assert_output ''                    # Vérifie que la sortie est une chaîne vide
}

@test "entrée avec espaces en début" {
    run bash -c "echo '   TestMystery' | ./mystery"   # Exécute le programme avec une entrée ayant des espaces en début
    assert_success                                # Vérifie le succès de l'exécution
    assert_output 'TestMystery'                       # Vérifie que la sortie a supprimé les espaces en début
}

@test "entrée avec espaces en fin" {
    run bash -c "echo 'TestMystery   ' | ./mystery"   # Entrée avec des espaces en fin
    assert_success
    assert_output 'TestMystery'                       # Vérifie que les espaces en fin sont supprimés
}

@test "entrée avec espaces en début et fin" {
    run bash -c "echo '   TestMystery   ' | ./mystery"   # Entrée avec espaces en début et en fin
    assert_success
    assert_output 'TestMystery'                          # Vérifie que les espaces en début et en fin sont supprimés
}

@test "entrée avec espaces internes" {
    run bash -c "echo 'TestMystery   avec espace' | ./mystery"   # Entrée avec espaces entre les mots
    assert_success
    assert_output 'TestMystery   avec espace'                    # Vérifie que les espaces internes sont conservés
}

@test "entrée avec seulement des espaces" {
    run bash -c "echo '    ' | ./mystery"   # Entrée ne contenant que des espaces
    assert_success
    assert_output ''                        # Vérifie que la sortie est vide après suppression des espaces
}

@test "entrées sur plusieurs lignes" {
    run bash -c "echo -e '   Ligne1   \n   Ligne2   ' | ./mystery"   # Entrée avec plusieurs lignes ayant des espaces
    assert_success
    assert_output 'Ligne1
Ligne2'   # Vérifie que les espaces en début et fin de chaque ligne sont supprimés
}

@test "entrées sur plusieurs lignes sans espaces au debut et a la fin" {
    run bash -c "echo -e 'Ligne1\nLigne2' | ./mystery"   # Entrée avec plusieurs lignes ayant des espaces
    assert_success
    assert_output 'Ligne1
Ligne2'   # Vérifie que les espaces en début et fin de chaque ligne sont supprimés
}

@test "entrée avec tabulations en début et fin" {
    run bash -c "echo -e '\t\tTestMystery\t\t' | ./mystery"  # Entrée avec tabulations en début et fin
    assert_success
    assert_output 'TestMystery'
}

@test "entrée avec seulement des tabulations" {
    run bash -c "echo -e '\t\t\t' | ./mystery"  # Entrée avec seulement des tabulations
    assert_success
    assert_output ''
}

