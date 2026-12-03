#include <stdio.h>
#include <errno.h>
#include <pthread.h>
#include "tatas.h"
#include "sem_tatas.h"
#include <string.h>


#include <stdlib.h>

//nombre d'écritures et de lectures a faire par les threads
#define nombreecritures 6400
#define nombrelectures 25400

// inspiré du cours
/* Initialisation */
//mutex pour protéger readcount et writecount
tatas_lock_t mutex_readcount; // protège readcount
tatas_lock_t mutex_writecount; // protège writecount
tatas_lock_t z; // un seul reader en attente
//les sémaphores pour gérer les accès à la base de ddonnées
sem_tatas_t wsem;       // accès exclusif à la db
sem_tatas_t rsem;       // pour bloquer des readers
int readcount=0;
int writecount=0;

int nombreecrivains; 
int nombrelecteurs;  

// inspiré du cours
void error(int err, char *msg) {
  fprintf(stderr,"%s a retourné %d, message d'erreur : %s\n",msg,err,strerror(errno));
  exit(EXIT_FAILURE);
}

// inspiré du cours
void write_database(void) {
  for (int i=0; i<10000; i++);
}

void read_database(void) {
  for (int i=0; i<10000; i++);
}

// fonction vides car l'énoncé le demande
void think_up_data(void) {}
void use_data_read(void) {}

// renvoier le nombre d'acces que le thread doit faire sur la base de données en prenant en compte son id et les autres threads du meme type
int nombreacces(int total, int id, int nombrethreads) {
  int partie = total / nombrethreads;   
  int reste = total % nombrethreads;  
  if (id < reste) {
    return partie + 1;
  }
  return partie;
}


// insipré du tp et adapté
/* Writer */
void *writer(void *arg)
{
  int id = *(int *) arg;
  int n = nombreacces(nombreecritures, id, nombreecrivains);
  for (int k = 0; k < n; k++)
  {
    think_up_data();

    tatas_lock(&mutex_writecount);
      // section critique - writecount
      writecount=writecount+1;
      if(writecount==1) {
        // premier writer arrive
        sem_tatas_wait(&rsem);
      }
    tatas_unlock(&mutex_writecount);

    sem_tatas_wait(&wsem);
      // section critique, un seul writer à la fois
      write_database();
    sem_tatas_post(&wsem);

    tatas_lock(&mutex_writecount);
      // section critique - writecount
      writecount=writecount-1;
      if(writecount==0) {
        // départ du dernier writer
        sem_tatas_post(&rsem);
      }
    tatas_unlock(&mutex_writecount);
  }
  return(NULL);
}

// Inspiré du cours
/* Reader */
void *reader(void *arg)
{
  int id = *(int *) arg;
  int n = nombreacces(nombrelectures, id, nombrelecteurs);
  for (int k = 0; k < n; k++)
  {
    tatas_lock(&z);
    // exclusion mutuelle, un seul reader en attente sur rsem
    sem_tatas_wait(&rsem);

    tatas_lock(&mutex_readcount);
      // exclusion mutuelle, readercount
      readcount=readcount+1;
      if (readcount==1) {
        // arrivée du premier reader
        sem_tatas_wait(&wsem);
      }
    tatas_unlock(&mutex_readcount);
    sem_tatas_post(&rsem);  // libération prochain reader/writer
    tatas_unlock(&z);

    read_database();

    tatas_lock(&mutex_readcount);
      // exclusion mutuelle, readcount
      readcount=readcount-1;
      if(readcount==0) {
        // départ du dernier reader
        sem_tatas_post(&wsem);
      }
    tatas_unlock(&mutex_readcount);
    use_data_read();
  }
  return(NULL);
}

int main(int argc, char *argv[]) {
  if (argc != 3) {
    fprintf(stderr, "Usage: %s <nombreecrivains> <nombrelecteurs>\n", argv[0]);
    return(EXIT_FAILURE);
  }
  nombreecrivains = atoi(argv[1]);
  nombrelecteurs = atoi(argv[2]);
  if (nombreecrivains <= 0 || nombrelecteurs <= 0) {
    fprintf(stderr, "nombreecrivains et nombrelecteurs doivent être > 0\n");
    return(EXIT_FAILURE);
  }

  int err;


  // ici on initialeise les mutex  et les sémaphores
  tatas_init(&mutex_readcount);
  tatas_init(&mutex_writecount);
  tatas_init(&z);

  sem_tatas_init(&wsem, 1);
  sem_tatas_init(&rsem, 1);

  // inspiré du cours
  pthread_t ecrivains[nombreecrivains];
  pthread_t lecteurs[nombrelecteurs];
  int argumentecrivian[nombreecrivains];
  int argumentlecteur[nombrelecteurs];

  for(int i=0;i<nombreecrivains;i++) {
    argumentecrivian[i]=i;
    err=pthread_create(&(ecrivains[i]),NULL,&writer,(void *) &(argumentecrivian[i]));
    if(err!=0)
      error(err,"pthread_create");
  }
  for(int i=0;i<nombrelecteurs;i++) {
    argumentlecteur[i]=i;
    err=pthread_create(&(lecteurs[i]),NULL,&reader,(void *) &(argumentlecteur[i]));
    if(err!=0)
      error(err,"pthread_create");
  }

  for(int i=0;i<nombreecrivains;i++) {
    err=pthread_join(ecrivains[i],NULL);
    if(err!=0)
      error(err,"pthread_join");
  }
  for(int i=0;i<nombrelecteurs;i++) {
    err=pthread_join(lecteurs[i],NULL);
    if(err!=0)
      error(err,"pthread_join");
  }


  return(EXIT_SUCCESS);
}