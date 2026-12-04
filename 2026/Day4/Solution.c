#include <stdio.h>
#include <string.h>

int solve(char buffer[15 * 4000])
{
	int n = strlen(buffer);

	int offset = 0;

	// ? at the start can be ignored
	for (int i = 0; i < n; i++) {
		if (buffer[i] == '?') {
			offset++;
		} else {
			break;
		}
	}

	for (int i = 0; i < n - offset; i++) {
		buffer[i] = buffer[i + offset];
	}
	buffer[n - offset] = 0;

	if (strlen(buffer) == 0) {
		return 1;
	}

	n = strlen(buffer);

	// tmp sequence, used to track current solution and can be printed for debugging
	char tmp_seq[15 * 4000] = {0};
	int res = n;
	for (int j = 1; j < res; j++) {
		strncpy(tmp_seq, buffer, 15 * 4000);
		for (int i = 0; i < n; i++) {
			if (tmp_seq[(i) % j] != '?' && buffer[i] != '?' &&
			    tmp_seq[(i) % j] != buffer[i]) {
				break;
			} else if (tmp_seq[(i) % j] == '?' && buffer[i] != '?') {
				tmp_seq[(i) % j] = buffer[i];
			}
			if (i == n - 1) {
				res = j;
			}
		}
	}

	return res;
}

int main()
{
	FILE *in = fopen("input.txt", "r");
	char buffer[15 * 4000];
	int res1 = 0;

	char full_qr[15 * 4000] = {0};
	while (fgets(buffer, 15, in)) {
		buffer[strlen(buffer) - 1] = 0;
		strcat(full_qr, buffer);
		res1 += solve(buffer);
	}

	printf("pt1: %i\n", res1);

	printf("pt2: %i\n", solve(full_qr));
	return 0;
}