#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#define SIZE 40
typedef struct {

  char name[40];
  int id;
  float average;

} Student;
bool write_data(char *filename, Student *school, int total);
Student *read_data(char *filename, int *total);
char *safe_name(char *input, Student *data);
int main() {
  Student *school;
  school = malloc(sizeof(Student) * 3);
  if (school == NULL) {
    fprintf(stderr, "Unable to allocate memory:");
    return EXIT_FAILURE;
  }

  printf("Enter student Data id,average,name:\n");
  strncpy(school[0].name, "X_linux", SIZE);
  school[0].id = 20;
  school[0].average = 89.0;

  strncpy(school[1].name, "Y_window", SIZE);
  school[1].id = 21;
  school[1].average = 92.0;

  strncpy(school[2].name, "Z_Macos", SIZE);
  school[2].id = 19;
  school[2].average = 98.0;
  if (write_data("student.bin", school, 3)) {
    printf("Sucess write data\n");
  } else {
    fprintf(stderr, "FAILIED TO WRITE DATA\n");
    return EXIT_FAILURE;
  }

  free(school);
  Student *file_data;
  int total;
  file_data = read_data("student.bin", &total);
  if (file_data == NULL) {
    fprintf(stderr, "FAILIED TO READ DATA\n");
    return EXIT_FAILURE;
  }

  for (int i = 0; i < total; i++) {

    printf("Student no: %i\n", i + 1);
    printf("Name:       %s\n", file_data[i].name);
    printf("ID         %d\n", file_data[i].id);
    printf("Ave        %3.3f\n\n", file_data[i].average);
  }

  free(file_data);
}

char *safe_name(char *input, Student *data) {

  if (fgets(input, sizeof(input), stdin)) {
    input[strcspn(input, "\n")] = '\0';
    strncpy(data->name, input, sizeof(data->name) - 1);
    data->name[sizeof(data->name) - 1] = '\0'; // Make sure it's null-terminated
  }
  return data->name;
}
bool write_data(char *filename, Student *school, int total) {
  FILE *fp;
  if ((fp = fopen(filename, "ab+")) == NULL) {
    fprintf(stderr, "Unable to open file\n");
    return false;
  }
  if ((fwrite(&total, sizeof(int), 1, fp) != 1)) {
    fprintf(stderr, "Unable to allocate initialize data\n");
    return false;
  }
  if ((fwrite(school, sizeof(Student), total, fp)) != (size_t)total) {
    fprintf(stderr, "Unable to write thet data\n");
    return false;
  }
  if (fclose(fp) == EOF) {
    return false;
  }
  return true;
}

Student *read_data(char *filename, int *total) {

  FILE *fp;
  if ((fp = fopen(filename, "rb")) == NULL) {
    fprintf(stderr, "Unable to open file\n");
    return NULL;
  }
  if (fread(total, sizeof(int), 1, fp) != 1) {
    fprintf(stderr, "Unable to allocate initialize data for reading\n");
    return NULL;
  }
  Student *data = malloc(sizeof(Student) * (*total));
  if (fread(data, sizeof(Student), *total, fp) != (size_t)*total) {
    fprintf(stderr, "Unable to read data\n");
    free(data);
    return NULL;
  }
  if (fclose(fp) == EOF) {
    fprintf(stderr, "Unable to close file\n");
    free(data);
    return NULL;
  }

  return data;
}
