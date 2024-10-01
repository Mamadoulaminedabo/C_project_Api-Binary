setup() {
    load './bats/bats-support/load'
    load './bats/bats-assert/load'
}

# Normal usage
# ------------

@test "./nbinaire 0" {
    run bash -c "./nbinaire 0"
    assert_output '0'
    assert_success
}

@test "./nbinaire 1" {
    run bash -c "./nbinaire 1"
    assert_output '1'
    assert_success
}

@test "./nbinaire 2" {
    run bash -c "./nbinaire 2"
    assert_output 10
    assert_success
}

@test "./nbinaire 5" {
    run bash -c "./nbinaire 5"
    assert_output 101
    assert_success
}

@test "./nbinaire 499" {
    run bash -c "./nbinaire 499"
    assert_output 111110011
    assert_success
}

@test "./nbinaire 20" {
    run bash -c "./nbinaire 20"
    assert_output 10100
    assert_success
}

# Errors
# ------

@test "./nbinaire with no argument" {
    run bash -c "./nbinaire"
    assert_output 'error: Exactly one argument must be provided'
    assert_failure 1
}

@test "./nbinaire a" {
    run bash -c "./nbinaire a"
    assert_output 'error: The argument must be an integer between 0 and 1000'
    assert_failure 1
}

@test "./nbinaire -1" {
    run bash -c "./nbinaire -1"
    assert_output 'error: The argument must be an integer between 0 and 1000'
    assert_failure 1
}

@test "./nbinaire 1001" {
    run bash -c "./nbinaire 1001"
    assert_output 'error: The argument must be an integer between 0 and 1000'
    assert_failure 1
}
