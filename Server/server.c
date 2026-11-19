#include "server.h"

Server* server;

// Control function Command interpreter (CTRL_FUNC__interpretCommand V2)
int CTRL_FUNC__interpretCommand(char buffer[]) {
	size_t t = 8;
	Token* tokens = tokenize(buffer, 8, &t);

	if(strcmp("create", tokens[0].text) == 0) {
		if(strcmp("ai", tokens[1].text) == 0) {
			CMI_commandsArgs[0] = malloc(8 * sizeof(void**));
			CMI_commandsArgs[0][0] = malloc((strlen(tokens[2].text) + 1) * sizeof(char));
			strcpy((char*)CMI_commandsArgs[0][0], tokens[2].text);

			CMI_commandsArgs[0][1] = malloc(sizeof(unsigned int));
			if(strcmp("cplugin", tokens[3].text) == 0) {
				(*(unsigned int*)CMI_commandsArgs[0][1]) = EM_ENTITY__TYPE_CPLUGIN;
			}
			else if(strcmp("engine", tokens[3].text) == 0) {
				(*(unsigned int*)CMI_commandsArgs[0][1]) = EM_ENTITY__TYPE_ENTITY_ENGINE;
			}
			else {
				fprintf(stderr, "[Controller iC V2] ERROR: Invalid command.\n");
				for(int i2 = 0; i2 < t; i2++) {
					free(tokens[i2].text);
				}
				return 0;
			}

			CMI_commandsArgs[0][2] = malloc((strlen(tokens[4].text) + 1) * sizeof(char));
			strcpy((char*)CMI_commandsArgs[0][2], tokens[4].text);

			CMI_commandsArgs[0][3] = malloc(sizeof(unsigned long long));
			(*(unsigned long long*)CMI_commandsArgs[0][3]) = atoll(tokens[5].text);

			CMI_commandsArgs[0][4] = malloc(sizeof(unsigned long long));
			(*(unsigned long long*)CMI_commandsArgs[0][4]) = atoll(tokens[6].text);

			CMI_commandsArgs[0][5] = malloc(sizeof(unsigned long long));
			(*(unsigned long long*)CMI_commandsArgs[0][5]) = atoll(tokens[7].text);

			long size = strlen(tokens[4].text) + 6;
			char* tempPATH = malloc(size * sizeof(char));
			strcpy(tempPATH, tokens[4].text);
			tempPATH[size - 6] = '.';
			tempPATH[size - 5] = 'i';
			tempPATH[size - 4] = 'n';
			tempPATH[size - 3] = 'f';
			tempPATH[size - 2] = 'o';
			tempPATH[size - 1] = '\0';

			size = 0;

			FILE* fptr = fopen(tempPATH, "r");
			if(fptr == NULL) {
				fprintf(stderr, "[Controller iC V2]: ERROR: Couldn't open file \"%s\".\n", tempPATH);
				for(int i2 = 0; i2 < 8 && i2 < t; i2++) {
					free(tokens[i2].text);
				}
				free(tempPATH);
				free(CMI_commandsArgs[0][0]);
				free(CMI_commandsArgs[0][1]);
				free(CMI_commandsArgs[0][2]);
				free(CMI_commandsArgs[0][3]);
				free(CMI_commandsArgs[0][4]);
				free(CMI_commandsArgs[0][5]);
				free(CMI_commandsArgs[0]);
				return 0;
			}

			fseek(fptr, 0, SEEK_END);
			size = ftell(fptr);

			if(size < 0) {
				fprintf(stderr, "[Controller iC V2]: ERROR: File \"%s\" is empty.\n", tempPATH);
				fclose(fptr);
				free(tempPATH);
				free(CMI_commandsArgs[0][0]);
				free(CMI_commandsArgs[0][1]);
				free(CMI_commandsArgs[0][2]);
				free(CMI_commandsArgs[0][3]);
				free(CMI_commandsArgs[0][4]);
				free(CMI_commandsArgs[0][5]);
				free(CMI_commandsArgs[0]);
				for(int i2 = 0; i2 < 8 && i2 < t; i2++) {
					free(tokens[i2].text);
				}
				return 0;
			}

			rewind(fptr);

			char* buf = malloc((size + 1) * sizeof(char));
			size_t bytes_read = fread(buf, 1, (size_t)size, fptr);
			fclose(fptr);
			buf[bytes_read] = '\0';

			size_t tokenCount = 0;
			Token* tempTOKENS = tokenize(buf, 1024, &tokenCount);

			void* mem = NULL;
			size_t tempSIZE = 0;
			size = 0;
			void* value = NULL;
			for(int i = 0; i < tokenCount; i++) {
				// NOTE: Check if .text is NULL
				if(tempTOKENS[i].text == NULL) {
					if(tempTOKENS[i].type == TOKEN__ASTERISK) {
						tempSIZE = sizeof(void*);
						size += tempSIZE;
					}
					else {
						fprintf(
							stderr,
							"[Controller iC V2]: ERROR: Invalid type in \"%s\".\n - See https://github.com/CaptainBear079/CMI-AGI/blob/main/docs/Entities/info_files.md\n",
							tempPATH
						);
						free(tempPATH);
						free(CMI_commandsArgs[0][0]);
						free(CMI_commandsArgs[0][1]);
						free(CMI_commandsArgs[0][2]);
						free(CMI_commandsArgs[0][3]);
						free(CMI_commandsArgs[0][4]);
						free(CMI_commandsArgs[0][5]);
						free(CMI_commandsArgs[0]);
						for(int i2 = 0; i2 < 8 && i2 < t; i2++) {
							free(tokens[i2].text);
						}
						return 0;
					}
				}
				else if(strcmp("int", tempTOKENS[i].text) == 0) {
					tempSIZE = sizeof(int);
					size += tempSIZE;
				}
				else {
					fprintf(
						stderr,
						"[Controller iC V2]: ERROR: Invalid type in \"%s\".\n - See https://github.com/CaptainBear079/CMI-AGI/blob/main/docs/Entities/info_files.md\n",
						tempPATH
					);
					free(tempPATH);
					free(CMI_commandsArgs[0][0]);
					free(CMI_commandsArgs[0][1]);
					free(CMI_commandsArgs[0][2]);
					free(CMI_commandsArgs[0][3]);
					free(CMI_commandsArgs[0][4]);
					free(CMI_commandsArgs[0][5]);
					free(CMI_commandsArgs[0]);
					for(int i2 = 0; i2 < 8 && i2 < t; i2++) {
						free(tokens[i2].text);
					}
					return 0;
				}

				i++;
				if(i >= tokenCount) {
					fprintf(
						stderr,
						"[Controller iC V2]: ERROR: The file \"%s\" is incomplete or corrupted.\n - See https://github.com/CaptainBear079/CMI-AGI/blob/main/docs/Entities/info_files.md\n",
						tempPATH
					);
					free(tempPATH);
					free(CMI_commandsArgs[0][0]);
					free(CMI_commandsArgs[0][1]);
					free(CMI_commandsArgs[0][2]);
					free(CMI_commandsArgs[0][3]);
					free(CMI_commandsArgs[0][4]);
					free(CMI_commandsArgs[0][5]);
					free(CMI_commandsArgs[0]);
					for(int i2 = 0; i2 < 8 && i2 < t; i2++) {
						free(tokens[i2].text);
					}
					return 0;
				}
				
				if(mem == NULL) {
					mem = malloc(size);
				}
				else {
					mem = realloc(mem, size);
				}

				if(tempTOKENS[i].type == TOKEN__SLASH && tempTOKENS[i + 2].type == TOKEN__COLON) {
					i += 3;
					if(strcmp("NULL", tempTOKENS[i].text) == 0) {
						if(sizeof(void*) > tempSIZE) {
							fprintf(
								stderr,
								"[Controller iC V2]: ERROR: The file \"%s\" contains a field set to a bigger value than the type.\n - See https://github.com/CaptainBear079/CMI-AGI/blob/main/docs/Entities/info_files.md\n",
								tempPATH
							);
							free(tempPATH);
							free(CMI_commandsArgs[0][0]);
							free(CMI_commandsArgs[0][1]);
							free(CMI_commandsArgs[0][2]);
							free(CMI_commandsArgs[0][3]);
							free(CMI_commandsArgs[0][4]);
							free(CMI_commandsArgs[0][5]);
							free(CMI_commandsArgs[0]);
							for(int i2 = 0; i2 < 8 && i2 < t; i2++) {
								free(tokens[i2].text);
							}
							return 0;
						}
						memcpy(&(mem[size - tempSIZE]), &value, sizeof(void*));
					}
					else if(strcmp("stdin", tempTOKENS[i].text) == 0) {
						if(sizeof(char*) > tempSIZE && sizeof(int) > tempSIZE) {
							fprintf(
								stderr,
								"[Controller iC V2]: ERROR: The file \"%s\" contains a field set to a bigger value than the type.\n - See https://github.com/CaptainBear079/CMI-AGI/blob/main/docs/Entities/info_files.md\n",
								tempPATH
							);
							free(tempPATH);
							free(CMI_commandsArgs[0][0]);
							free(CMI_commandsArgs[0][1]);
							free(CMI_commandsArgs[0][2]);
							free(CMI_commandsArgs[0][3]);
							free(CMI_commandsArgs[0][4]);
							free(CMI_commandsArgs[0][5]);
							free(CMI_commandsArgs[0]);
							for(int i2 = 0; i2 < 8 && i2 < t; i2++) {
								free(tokens[i2].text);
							}
							return 0;
						}

						// Printing the prompt
						if(tempTOKENS[i + 1].type == TOKEN__HASHTAG) {
							i += 2;
							printf("%s", tempTOKENS[i].text);
							fflush(stdout);
						}

						if(sizeof(int) == tempSIZE) {
							int temp = 0;
							scanf("%d", &temp);
							memcpy(&(mem[size - tempSIZE]), &temp, sizeof(int));
						}
						else if(sizeof(char*) == tempSIZE) {
							char* temp = malloc(256 * sizeof(char));
							scanf("%s", temp);
							memcpy(&(mem[size - tempSIZE]), &temp, sizeof(char*));
						}
						else {
							fprintf(
								stderr,
								"[Controller iC V2]: ERROR: The file \"%s\" Tries to assign user input to a unsupported type.\n - See https://github.com/CaptainBear079/CMI-AGI/blob/main/docs/Entities/info_files.md\n",
								tempPATH
							);
							free(tempPATH);
							free(CMI_commandsArgs[0][0]);
							free(CMI_commandsArgs[0][1]);
							free(CMI_commandsArgs[0][2]);
							free(CMI_commandsArgs[0][3]);
							free(CMI_commandsArgs[0][4]);
							free(CMI_commandsArgs[0][5]);
							free(CMI_commandsArgs[0]);
							for(int i2 = 0; i2 < 8 && i2 < t; i2++) {
								free(tokens[i2].text);
							}
							return 0;
						}
					}
					else {
						fprintf(
							stderr,
							"[Controller iC V2]: ERROR: The file \"%s\" contains an invalid value.\n - See https://github.com/CaptainBear079/CMI-AGI/blob/main/docs/Entities/info_files.md\n",
							tempPATH
						);
						free(tempPATH);
						free(CMI_commandsArgs[0][0]);
						free(CMI_commandsArgs[0][1]);
						free(CMI_commandsArgs[0][2]);
						free(CMI_commandsArgs[0][3]);
						free(CMI_commandsArgs[0][4]);
						free(CMI_commandsArgs[0][5]);
						free(CMI_commandsArgs[0]);
						for(int i2 = 0; i2 < 8 && i2 < t; i2++) {
							free(tokens[i2].text);
						}
						return 0;
					}
				}
			}

			CMI_commandsArgs[0][6] = mem;
			CMI_commandsArgs[0][7] = malloc(sizeof(size_t));
			(*(size_t*)CMI_commandsArgs[0][7]) = size;

			free(tempPATH);
			for(int i2 = 0; i2 < tokenCount; i2++) {
				free(tempTOKENS[i2].text);
			}
			for(int i2 = 0; i2 < t; i2++) {
				free(tokens[i2].text);
			}
			return CMI__CTRL_FUNC__CREATE_AI;
		}
		else if(strcmp("3d", tokens[2].text) == 0) {
			// INDEV
			for(int i2 = 0; i2 < t; i2++) {
				free(tokens[i2].text);
			}
			return CMI__CTRL_FUNC__CREATE_3D;
		}
		else {
			fprintf(stderr, "[Controller iC V2]: ERROR: Invalid command.");
			for(int i2 = 0; i2 < t; i2++) {
				free(tokens[i2].text);
			}
			return 0; // Invalid command
		}
	}
	else {
		int temp = 0;
		if(strcmp("start", tokens[0].text) == 0) {
			temp = CMI__CTRL_FUNC__START_SIMULATION;
		}
		else if(strcmp("kill", tokens[0].text) == 0) {
			temp = CMI__CTRL_FUNC__KILL_SIMULATION;
		}
		else if(strcmp("quit", tokens[0].text) == 0) {
			temp = CMI__CTRL_FUNC__QUIT;
		}
		
		for(int i2 = 0; i2 < t; i2++) {
			free(tokens[i2].text);
		}
		return temp;
	}
	
	fprintf(stderr, "[Controller iC V2]: ERROR: No or Invalid command.");
	return 0; // No/Invalid command
}

// Control function
int controlFunction() {
	// Variables
	char buffer[257];
	buffer[256] = '\0';
	fd_set cmd, cmd_copy;
	FD_ZERO(&cmd);
	FD_SET(STDIN_FILENO, &cmd);
	struct timeval timeout;
	timeout.tv_sec = 0;
	timeout.tv_usec = 10000;

	// Print first command prompt
	printf("\n$ ");
	fflush(stdout);

	// Command loop
	while(true) {
		// Reset noNextCommand flag
		CMI_noNextCommand = false;

		// Reset buffer
		for(int i = 0; i < 256; i++) {
			buffer[i] = '\0';
		}

		// Check for stdin input
		cmd_copy = cmd;
		if(select(STDIN_FILENO + 1, &cmd_copy, NULL, NULL, &timeout) < 0) {
			fprintf(stderr, "[Controller] Error while waiting for input from stdin.\n");
			return 1;
		}

		// Read input
		if(FD_ISSET(STDIN_FILENO, &cmd_copy)) {
			fgets(buffer, sizeof(buffer), stdin);

			// Interpret command
			CMI_commands[0] = CTRL_FUNC__interpretCommand(buffer);
		}

		// Execute commands
		for(int i = 0; i < 6; i++) {
			switch(CMI_commands[i]) {
				// No command
				case CMI__CTRL_FUNC__NO_COMMAND: { if(i == 0) { CMI_noNextCommand = true; } } break;

				// Create AI
				case CMI__CTRL_FUNC__CREATE_AI: {
					EM__createEntity(
						&CMI_entityManager, (char*)CMI_commandsArgs[i][0], *((unsigned int*)CMI_commandsArgs[i][1]), (char*)CMI_commandsArgs[i][2],
						*((unsigned long long*)CMI_commandsArgs[i][3]), *((unsigned long long*)CMI_commandsArgs[i][4]), *((unsigned long long*)CMI_commandsArgs[i][5])
					);
					EM__setDataSection(&CMI_entityManager, CMI_entityManager.entityCount - 1, CMI_commandsArgs[i][6], *((size_t*)CMI_commandsArgs[i][7]));
					for(int i2 = 0; i2 < 8; i2++) {
						free(CMI_commandsArgs[i][i2]);
					}
					free(CMI_commandsArgs[i]);
				} break;

				// INDEV
				// Import AI
				case CMI__CTRL_FUNC__IMPORT_AI: {} break;

				// INDEV
				// Export AI
				case CMI__CTRL_FUNC__EXPORT_AI: {} break;

				// Remove AI
				case CMI__CTRL_FUNC__REMOVE_AI: {
					EM__removeEntity(&CMI_entityManager, *((unsigned int*)CMI_commandsArgs[i][0]), false);
					free(CMI_commandsArgs[i][0]);
					free(CMI_commandsArgs[i]);
				} break;

				// INDEV
				// Create 3D Model
				case CMI__CTRL_FUNC__CREATE_3D: {} break;

				// INDEV
				// Import 3D Model
				case CMI__CTRL_FUNC__IMPORT_3D: {} break;

				// INDEV
				// Export 3D Model
				case CMI__CTRL_FUNC__EXPORT_3D: {} break;

				// Remove 3D Model
				case CMI__CTRL_FUNC__REMOVE_3D: {} break;

				// Start Simulation
				case CMI__CTRL_FUNC__START_SIMULATION: {
					printf("[Controller] Starting simulation...");
					fflush(stdout);
					EM__startSimulation(&CMI_entityManager);
					printf(" Success!\n");
				} break;

				// Kill Simulation
				case CMI__CTRL_FUNC__KILL_SIMULATION: {
					printf("[Controller] Ending simulation...");
					fflush(stdout);
					EM__quitSimulation(&CMI_entityManager);
					printf(" Success!\n");
				} break;

				// Quit program
				case CMI__CTRL_FUNC__QUIT: {
					printf("\n");
					return 0;
				} break;
				default: {
					fprintf(stderr, "[Controller]: ERROR: Invalid command. Exit code: %d\n", CMI_ERROR__INVALID_COMMAND);
					return CMI_ERROR__INVALID_COMMAND;
				} break;
			}

			// Reset command buffer entry
			CMI_commands[i] = 0;
		}

		// Print command prompt
		if(!CMI_noNextCommand) {
			printf("\n$ ");
			fflush(stdout);
		}
	}
	return 0;
}

int main(int argc, char* argv[]) {
	//
	// Setup
	//
	// - Init server
	server = malloc(sizeof(Server));
	//   - Argument bitmap
	server->args = 0;

	printf("[Setup]: Interpreting arguments...\n");
	// - Interpreting arguments
	for(int i = 1; i < argc; i++) {
		if(strcmp("--restore", argv[i]) == 0) {
			CMI_args = CMI_args | CMI__ARG_RESTORE_SESSION;
		}
	}
	if(CMI_args & CMI__ARG_RESTORE_SESSION) {
		loadSave(CMI_save); // INDEV
	}

	printf("[Setup]: Preparing entity manager...\n");
	// - Prepare entity manager
	EM__init(&CMI_entityManager, (CMI_args & CMI__ARG_GUI_MODE));

	//
	// Main loop
	//
	int exitCode = controlFunction();

	//
	// Cleanup
	//
	return exitCode;
}
