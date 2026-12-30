#include <cstddef>
#include <iostream>

#include "Parser.hpp"
#include "Utils.hpp"

/*
 * Pourquoi ce constructeur a été réécrit
 *
 * Avant, le code posait une question par option connue ("-s est-il dans av ?",
 * "-r est-il dans av ?") avec std::find. Un argument que personne ne cherchait,
 * comme -z, n'était donc jamais examiné : le programme continuait et chiffrait
 * les fichiers comme si -z n'avait pas été tapé.
 *
 * Maintenant le sens est inversé : on parcourt av une seule fois, et chaque
 * argument doit entrer dans une catégorie. Ce qui n'entre dans aucune catégorie
 * est une erreur, et on quitte avant d'avoir touché au moindre fichier.
 */
Parser::Parser(int ac, char **av) {
	this->option_field = 0;

	bool key_set = false;

	for (int i = 1; i < ac; i++) {
		const std::string arg = av[i];

		if (arg == "-h" || arg == "--help") {
			utils::usage(av[0]);
			exit(0);
		} else if (arg == "-v" || arg == "--version") {
			std::cout << "program version: " << PROGRAM_VERSION << std::endl;
			exit(0);
		} else if (arg == "-s" || arg == "--silent") {
			this->option_field |= OPT_SILENT;
		}
		else if (arg == "-r" || arg == "--reverse") {
			if (i + 1 >= ac) {
				std::cerr << "Error: --reverse/-r requires a key argument" << std::endl;
				exit(1);
			}
			if (key_set) {
				std::cerr << "Error: key given twice" << std::endl;
				exit(1);
			}
			this->option_field |= OPT_REVERSE;
			this->key = av[++i];
			key_set = true;
		}
		else if (arg[0] == '-') {
			std::cerr << "Error: unknown option '" << arg << "'" << std::endl;
			exit(1);
		}
		else {
			if (key_set) {
				std::cerr << "Error: unexpected argument '" << arg << "'" << std::endl;
				exit(1);
			}
			this->key = arg;
			key_set = true;
		}
	}

	if (!key_set) {
		std::cerr << "Error: missing key" << std::endl;
		exit(1);
	}
	if (this->key.length() < 16) {
		std::cerr << "Error: key must be at least 16 characters" << std::endl;
		exit(1);
	}
}

int Parser::getOptionfield(void) const {
	return this->option_field;
}

std::string Parser::getKey(void) const {
	return this->key;
}
