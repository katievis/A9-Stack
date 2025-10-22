#define CATCH_CONFIG_MAIN
#include "catch/catch.hpp"
#include "algos.hpp"
#include <stack>
#include <queue>

// Problem 1: removeDuplicates 
TEST_CASE("removeDuplicates basic cases") {
    REQUIRE(removeDuplicates("abbaca") == "ca");
    REQUIRE(removeDuplicates("abccba") == "");
    REQUIRE(removeDuplicates("") == "");
    REQUIRE(removeDuplicates("abcde") == "abcde");
}

TEST_CASE("removeDuplicates repeated characterss") {
    REQUIRE(removeDuplicates("aaaaa") == "a");
    REQUIRE(removeDuplicates("aaaa") == "");
    REQUIRE(removeDuplicates("1122334455") == "");
    REQUIRE(removeDuplicates("abbaa") == "a");
}


// Problem 2: clean_backspace_string 
TEST_CASE("clean_backspace_string simple") {
    REQUIRE(clean_backspace_string("ab<c") == "ac");
    REQUIRE(clean_backspace_string("ab<<") == "");
    REQUIRE(clean_backspace_string("a<<b<<") == "");
    REQUIRE(clean_backspace_string("<") == "");
    REQUIRE(clean_backspace_string("<<a") == "a");
}

TEST_CASE("clean_backspace_string mixed") {
    REQUIRE(clean_backspace_string("a<bc<d") == "bd");
    REQUIRE(clean_backspace_string("abc<<d<e") == "ae");
    REQUIRE(clean_backspace_string("<<<<") == "");
}


// Problem 3: stack_contains_restore 
TEST_CASE("stack_contains_restore finds top, bottom, middle, and absent elements") {
    std::stack<int> S;
    std::queue<int> Q;

    // Push bottom -> top: 1,2,3,4,5
    for (int i = 1; i <= 5; ++i) S.push(i);

    // Copy 
    std::stack<int> original = S;

    SECTION("x = 5 (top)") {
        REQUIRE(stack_contains_restore(S, Q, 5));
        REQUIRE(Q.empty());
    }

    SECTION("x = 1 (bottom)") {
        REQUIRE(stack_contains_restore(S, Q, 1));
        REQUIRE(Q.empty());
    }

    SECTION("x = 3 (middle)") {
        REQUIRE(stack_contains_restore(S, Q, 3));
        REQUIRE(Q.empty());
    }

    SECTION("x = 10 (absent)") {
        REQUIRE_FALSE(stack_contains_restore(S, Q, 10));
        REQUIRE(Q.empty());
    }

    // Ensure stack restores
    while (!S.empty() && !original.empty()) {
        REQUIRE(S.top() == original.top());
        S.pop();
        original.pop();
    }
    REQUIRE(S.empty());
    REQUIRE(original.empty());
}

TEST_CASE("stack_contains_restore handles edge cases") {
    std::stack<int> S;
    std::queue<int> Q;

    SECTION("Empty stack") {
        REQUIRE_FALSE(stack_contains_restore(S, Q, 5));
        REQUIRE(Q.empty());
    }

    SECTION("Single element present") {
        S.push(5);
        REQUIRE(stack_contains_restore(S, Q, 5));
        REQUIRE(Q.empty());
        REQUIRE(S.top() == 5);
    }

    SECTION("Single element absent") {
        S.push(5);
        REQUIRE_FALSE(stack_contains_restore(S, Q, 10));
        REQUIRE(Q.empty());
        REQUIRE(S.top() == 5);
    }

    SECTION("Throws when Q is not empty") {
        S.push(1); S.push(2);
        Q.push(42);
        REQUIRE_THROWS_AS(stack_contains_restore(S, Q, 2), std::invalid_argument);
    }
}
