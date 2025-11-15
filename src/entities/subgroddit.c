// #include "subgroddit.h"
// #include <stdlib.h>


// Subgroddit* CreateSubgroddit(const char* id, const char* name) {
// 	Subgroddit* newSubgroddit = (Subgroddit*)malloc(sizeof(Subgroddit));
// 	if (newSubgroddit != NULL) {
// 		strncpy(newSubgroddit->subgrodditId, id, sizeof(newSubgroddit->subgrodditId) - 1);
// 		newSubgroddit->subgrodditId[sizeof(newSubgroddit->subgrodditId) - 1] = '\0';
// 		strncpy(newSubgroddit->name, name, sizeof(newSubgroddit->name) - 1);
// 		newSubgroddit->name[sizeof(newSubgroddit->name) - 1] = '\0';
// 		newSubgroddit->posts.head = NULL; // Initialize the posts list
// 	}
// 	return newSubgroddit;
// }

// Subgroddit* FindSubgroddit(List* subgroddits, const char* name) {
// 	Address current = subgroddits->head;
// 	while (current != NULL) {
// 		Subgroddit* s = (Subgroddit*)current->info;
// 		if (strcmp(s->name, name) == 0) {
// 			return s;
// 		}
// 		current = current->next;
// 	}
// 	return NULL;
// }

// void InsertSubgroddit(List* subgroddits, Subgroddit* s) {
// 	InsertLast(subgroddits, (ElType)s);
// }

// boolean DeleteSubgroddit(List* subgroddits, const char* name) {
// 	Address current = subgroddits->head;
// 	Address prev = NULL;
// 	while (current != NULL) {
// 		Subgroddit* s = (Subgroddit*)current->info;
// 		if (strcmp(s->name, name) == 0) {
// 			// Found the subgroddit to delete
// 			if (prev == NULL) {
// 				// Deleting head
// 				subgroddits->head = current->next;
// 			} else {
// 				prev->next = current->next;
// 			}
// 			free(s); // Free the subgroddit memory
// 			free(current); // Free the node memory
// 			return true;
// 		}
// 		prev = current;
// 		current = current->next;
// 	}
// 	return false; // Not found
// }

// boolean SubgrodditExists(List* subgroddits, const char* name) {
// 	return FindSubgroddit(subgroddits, name) != NULL;
// }
