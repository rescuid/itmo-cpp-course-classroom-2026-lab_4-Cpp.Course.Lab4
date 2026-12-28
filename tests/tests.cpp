#include <catch2/catch_all.hpp>

#include <cstdio>
#include <fstream>
#include <memory>
#include <string>
#include <utility>

#include "resource_error.hpp"
#include "file_handle.hpp"
#include "resource_manager.hpp"

using namespace lab4::resource;

static const std::string TEST_FILE = "test_resource.txt";

void create_test_file(const std::string& content = "Hello, RAII!") {
    std::ofstream file(TEST_FILE);
    file << content;
}

void remove_test_file() {
    std::remove(TEST_FILE.c_str());
}

TEST_CASE("FileHandle opens file", "[file_handle]") {
    create_test_file();

    {
        FileHandle file(TEST_FILE, "r");

        REQUIRE(file.is_open());
        REQUIRE(file.path() == TEST_FILE);
    }

    remove_test_file();
}

TEST_CASE("FileHandle reads file", "[file_handle]") {
    create_test_file("Test content");

    {
        FileHandle file(TEST_FILE, "r");

        REQUIRE(file.read_all() == "Test content");
    }

    remove_test_file();
}

TEST_CASE("FileHandle closes file", "[file_handle]") {
    create_test_file();

    {
        FileHandle file(TEST_FILE, "r");

        REQUIRE(file.is_open());

        file.close();

        REQUIRE_FALSE(file.is_open());
    }

    remove_test_file();
}

TEST_CASE("FileHandle throws error when opening nonexistent file", "[file_handle]") {
    REQUIRE_THROWS_AS(
        FileHandle("nonexistent_file.txt", "r"),
        ResourceError
    );
}

TEST_CASE("FileHandle throws error when reading closed file", "[file_handle]") {
    create_test_file();

    {
        FileHandle file(TEST_FILE, "r");

        file.close();

        REQUIRE_THROWS_AS(file.read_all(), ResourceError);
    }

    remove_test_file();
}

TEST_CASE("FileHandle supports move constructor", "[file_handle]") {
    create_test_file();

    {
        FileHandle first(TEST_FILE, "r");
        FileHandle second(std::move(first));

        REQUIRE_FALSE(first.is_open());
        REQUIRE(second.is_open());
    }

    remove_test_file();
}

TEST_CASE("FileHandle supports move assignment", "[file_handle]") {
    create_test_file();

    {
        FileHandle first(TEST_FILE, "r");
        FileHandle second;

        second = std::move(first);

        REQUIRE_FALSE(first.is_open());
        REQUIRE(second.is_open());
    }

    remove_test_file();
}

TEST_CASE("ResourceManager supports shared ownership", "[resource_manager]") {
    create_test_file();

    {
        ResourceManager manager;

        auto first = manager.get(TEST_FILE);
        auto second = manager.get(TEST_FILE);

        REQUIRE(first == second);

        first.reset();

        REQUIRE(second->is_open());

        second.reset();

        REQUIRE(manager.open_count() == 0);
    }

    remove_test_file();
}

TEST_CASE("ResourceManager returns cached resource", "[resource_manager]") {
    create_test_file();

    {
        ResourceManager manager;

        auto first = manager.get(TEST_FILE);
        auto second = manager.get(TEST_FILE);

        REQUIRE(first.get() == second.get());
    }

    remove_test_file();
}

TEST_CASE("ResourceManager counts open resources", "[resource_manager]") {
    create_test_file();

    {
        ResourceManager manager;

        REQUIRE(manager.open_count() == 0);

        auto file = manager.get(TEST_FILE);

        REQUIRE(manager.open_count() == 1);

        file.reset();

        REQUIRE(manager.open_count() == 0);
    }

    remove_test_file();
}

TEST_CASE("ResourceManager reopens expired resource", "[resource_manager]") {
    create_test_file();

    {
        ResourceManager manager;

        {
            auto first = manager.get(TEST_FILE);

            REQUIRE(first->is_open());
        }

        auto second = manager.get(TEST_FILE);

        REQUIRE(second->is_open());
    }

    remove_test_file();
}

TEST_CASE("ResourceManager throws error when opening nonexistent file", "[resource_manager]") {
    ResourceManager manager;

    REQUIRE_THROWS_AS(
        manager.get("nonexistent_file.txt"),
        ResourceError
    );
}