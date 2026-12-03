#include <stdio.h>
#include <errno.h>
#include <pthread.h>
#include "tas.h"
#include "sem_tas.h"
#include <string.h>


#include <stdlib.h>

//nombre d'écritures et de lectures a faire par les threads
#define nombreecritures 6400
#define nombrelectures 25400

// inspiré du cours
/* Initialisation */
//mutex pour protéger readcount et writecount
tas_lock_t mutex_readcount; // protège readcount
tas_lock_t mutex_writecount; // protège writecount
tas_lock_t z; // un seul reader en attente
//les sémaphores pour gérer les accès à la base de ddonnées
sem_tas_t wsem;       // accès exclusif à la db
sem_tas_t rsem;       // pour bloquer des readers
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

    tas_lock(&mutex_writecount);
      // section critique - writecount
      writecount=writecount+1;
      if(writecount==1) {
        // premier writer arrive
        sem_tas_wait(&rsem);
      }
    tas_unlock(&mutex_writecount);

    sem_tas_wait(&wsem);
      // section critique, un seul writer à la fois
      write_database();
    sem_tas_post(&wsem);

    tas_lock(&mutex_writecount);
      // section critique - writecount
      writecount=writecount-1;
      if(writecount==0) {
        // départ du dernier writer
        sem_tas_post(&rsem);
      }
    tas_unlock(&mutex_writecount);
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
    tas_lock(&z);
    // exclusion mutuelle, un seul reader en attente sur rsem
    sem_tas_wait(&rsem);

    tas_lock(&mutex_readcount);
      // exclusion mutuelle, readercount
      readcount=readcount+1;
      if (readcount==1) {
        // arrivée du premier reader
        sem_tas_wait(&wsem);
      }
    tas_unlock(&mutex_readcount);
    sem_tas_post(&rsem);  // libération prochain reader/writer
    tas_unlock(&z);

    read_database();

    tas_lock(&mutex_readcount);
      // exclusion mutuelle, readcount
      readcount=readcount-1;
      if(readcount==0) {
        // départ du dernier reader
        sem_tas_post(&wsem);
      }
    tas_unlock(&mutex_readcount);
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
  tas_init(&mutex_readcount);
  tas_init(&mutex_writecount);
  tas_init(&z);

  sem_tas_init(&wsem, 1);
  sem_tas_init(&rsem, 1);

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