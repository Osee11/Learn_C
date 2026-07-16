#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/soundcard.h>
#include <fcntl.h>
#include <math.h>

#define SAMPLE_RATE 44100
#define DURATION 5
#define AMPLITUDE 32760

// Fonction qui génère une onde complexe (mélange de plusieurs fréquences avec modulation)
void generate_sound(int fd, double frequency, double mod_freq, double duration) {
    int num_samples = SAMPLE_RATE * duration;
    short buffer[1024];
    int samples_remaining = num_samples;
    
    while (samples_remaining > 0) {
        int to_write = (samples_remaining > 1024) ? 1024 : samples_remaining;
        
        for (int i = 0; i < to_write; i++) {
            double t = (double)(num_samples - samples_remaining + i) / SAMPLE_RATE;
            
            // Onde principale avec distorsion non-linéaire
            double main_wave = sin(2 * M_PI * frequency * t);
            
            // Modulation de fréquence (FM)
            double fm = sin(2 * M_PI * mod_freq * t);
            double modulated = sin(2 * M_PI * frequency * t + 5.0 * fm);
            
            // Harmonics générés par une fonction non-linéaire (carré arrondi)
            double harmonic = tanh(5.0 * main_wave);
            
            // Bruit fractal (effet "granular")
            double noise = (double)rand() / RAND_MAX * 0.1 * sin(2 * M_PI * 2000 * t * t);
            
            // Mixage des composantes
            double sample = 0.4 * modulated + 0.3 * harmonic + 0.2 * main_wave + noise;
            
            // Clipping artistique (distorsion contrôlée)
            if (sample > 1.0) sample = 1.0;
            if (sample < -1.0) sample = -1.0;
            
            buffer[i] = (short)(sample * AMPLITUDE);
        }
        
        write(fd, buffer, to_write * sizeof(short));
        samples_remaining -= to_write;
    }
}

int main() {
    int fd = open("/dev/dsp", O_WRONLY);
    if (fd < 0) {
        // Fallback: écrire un fichier WAV brut
        fd = open("output.raw", O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd < 0) {
            perror("Impossible d'ouvrir le périphérique audio ou de créer le fichier");
            return 1;
        }
        printf("Génération dans output.raw (jouez avec 'aplay -r 44100 -f S16_LE output.raw')\n");
    } else {
        // Configurer le périphérique audio
        int format = AFMT_S16_LE;
        ioctl(fd, SNDCTL_DSP_SETFMT, &format);
        int channels = 1;
        ioctl(fd, SNDCTL_DSP_CHANNELS, &channels);
        int speed = SAMPLE_RATE;
        ioctl(fd, SNDCTL_DSP_SPEED, &speed);
    }
    
    printf("Génération de la séquence musicale...\n");
    
    // Séquence d'accords algorithmiques
    double notes[] = {261.63, 329.63, 392.00, 523.25, 659.25, 783.99}; // Do, Mi, Sol, Do, Mi, Sol
    int num_notes = sizeof(notes) / sizeof(notes[0]);
    
    for (int i = 0; i < num_notes; i++) {
        double freq = notes[i];
        double mod = notes[(i + 2) % num_notes] / 2; // Modulation harmonique
        printf("Note %d: %.2f Hz\n", i+1, freq);
        generate_sound(fd, freq, mod, 0.8);
        
        // Petit silence entre les notes
        short silence[4410] = {0};
        write(fd, silence, sizeof(silence));
    }
    
    // Finale : une montée en fréquence (effet "sirène")
    printf("Finale : sweep de fréquence\n");
    for (double f = 200; f <= 2000; f += 50) {
        generate_sound(fd, f, f/2, 0.05);
    }
    
    close(fd);
    printf("Terminé !\n");
    return 0;
}

/*
# Compiler
gcc -o musique musique.c -lm

# Exécuter (nécessite OSS ou ALSA avec compatibilité OSS)
./musique

# Si ça ne fonctionne pas, vous aurez un fichier output.raw
# Jouez-le avec :
aplay -r 44100 -f S16_LE output.raw
# ou
ffplay -f s16le -ar 44100 -ac 1 output.raw
*/