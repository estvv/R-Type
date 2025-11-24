find_package(asio CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)

# 1. Création de la librairie 'common' (D'abord, comme ça la cible existe)
file(GLOB_RECURSE COMMON_SRC "${CMAKE_CURRENT_SOURCE_DIR}/source/*.cpp")

add_library(common STATIC ${COMMON_SRC})

target_compile_options(common PRIVATE
    -W -Wall -Wextra -Werror
)

# Includes internes de common
target_include_directories(common PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

# 2. Gestion Robuste d'Asio
message(STATUS "--- [R-Type] Configuration Asio ---")

# Étape A : On cherche sur le système (Pour la CI / Linux avec apt-get)
find_path(ASIO_SYSTEM_PATH "asio.hpp")

if(ASIO_SYSTEM_PATH)
    message(STATUS "   -> Asio trouvé sur le système : ${ASIO_SYSTEM_PATH}")
    # On ajoute juste le dossier d'include. Pas de link librairie !
    target_include_directories(common PUBLIC ${ASIO_SYSTEM_PATH})
else()
    message(STATUS "   -> Asio NON trouvé sur le système. Téléchargement via FetchContent...")
    
    # Étape B : Téléchargement (Pour Windows / Mac / Dev local sans install)
    include(FetchContent)
    FetchContent_Declare(
        asio
        GIT_REPOSITORY https://github.com/chriskohlhoff/asio.git
        GIT_TAG        asio-1-30-2
    )
    FetchContent_MakeAvailable(asio)

    # On utilise le dossier source téléchargé
    if(asio_SOURCE_DIR)
        message(STATUS "   -> Asio téléchargé dans : ${asio_SOURCE_DIR}")
        target_include_directories(common PUBLIC "${asio_SOURCE_DIR}/include")
    else()
        message(FATAL_ERROR "   [ERREUR] Impossible de télécharger Asio !")
    endif()
endif()

message(STATUS "-----------------------------------")

# 3. Définition Standalone (Toujours requise)
target_compile_definitions(common PUBLIC
    ASIO_STANDALONE
)

target_link_libraries(common PUBLIC asio::asio)
target_link_libraries(common PUBLIC nlohmann_json::nlohmann_json)
