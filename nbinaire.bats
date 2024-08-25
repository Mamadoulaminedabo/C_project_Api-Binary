setup() {
    load 'bats/bats-support/load'
    load 'bats/bats-assert/load'
}

# Normal usage
# ------------

@test "./nbinaire 0" {
    skip
    run ./nbinaire 0
    assert_output 0
    assert_success
}

@test "./nbinaire 1" {
    skip
    run ./nbinaire 1
    assert_output 1
    assert_success
}

@test "./nbinaire 2" {
    skip
    run ./nbinaire 2
    assert_output 10
    assert_success
}

@test "./nbinaire 5" {
    skip
    run ./nbinaire 5
    assert_output 101
    assert_success
}

@test "./nbinaire 499" {
    skip
    run ./nbinaire 499
    assert_output 111110011
    assert_success
}

@test "./nbinaire 20" {
    skip
    run ./nbinaire 20
    assert_output 10100
    assert_success
}

# Errors
# ------

@test "./nbinaire with no argument" {
    skip
    run ./nbinaire
    assert_output 'error: Exactly one argument must be provided'
    assert_failure 1
}

@test "./nbinaire a" {
    skip
    run ./nbinaire a
    assert_output 'error: The argument must be an integer between 0 and 1000'
    assert_failure 1
}

@test "./nbinaire -1" {
    skip
    run ./nbinaire -1
    assert_output 'error: The argument must be an integer between 0 and 1000'
    assert_failure 1
}

@test "./nbinaire 1001" {
    skip
    run ./nbinaire 1001
    assert_output 'error: The argument must be an integer between 0 and 1000'
    assert_failure 1
}
