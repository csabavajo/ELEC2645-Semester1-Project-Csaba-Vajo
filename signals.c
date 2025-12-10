#include "signals.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "pbPlots.h"
#include "supportLib.h"

#define MAX_SAMPLES 5000          // maximum number of samples that can be handled
#define PI 3.14159265358979323846f // value of pi used in sine wave generation

typedef struct
{
    // struct that stores all signal-related information and statistics
    char type[32];
    int n_samples;
    float sampling_rate;
    float *samples;
    float amplitude;
    float mean;
    float rms;
    float peak_to_peak;
    float min;
    float max;
    float frequency;
} Signal;

// compute statistical properties of signals: mean, RMS, min, max, peak to peak, amplitude
static void compute_statistics(Signal *sig)
{
    float sum = 0.0f, sum_sq = 0.0f;
    float minv = sig->samples[0];
    float maxv = sig->samples[0];

    for (int i = 0; i < sig->n_samples; i++)
    {
        float v = sig->samples[i];
        sum += v;
        sum_sq += v * v;
        if (v > maxv) maxv = v;
        if (v < minv) minv = v;
    }

    sig->mean = sum / sig->n_samples;
    sig->rms = sqrtf(sum_sq / sig->n_samples);
    sig->max = maxv;
    sig->min = minv;
    sig->peak_to_peak = maxv - minv;
    sig->amplitude = fmaxf(fabsf(maxv), fabsf(minv));
}

// unit conversion functions
float convert_amp(float v, char unit) //converts amplitude units
{
    switch (unit)
    {
        case 'V': return v; //volts, no conversion
        case 'm': return v / 1000.0f; //millivolts to volts
        case 'u': return v / 1e6f; //microvolts to volts
        default: return v;
    }
}

float convert_freq(float f, char unit)//converts frequency units
{
    switch (unit)
    {
        case 'H': return f; //hertz, no conversion
        case 'k': return f * 1000.0f; //kilohertz to hertz
        case 'M': return f * 1e6f; //megahertz to hertz
        default: return f;
    }
}

float convert_rate(float r, char unit) //converts sampling rate units
{
    switch (unit)
    {
        case 'H': return r; //hertz, no conversion
        case 'k': return r * 1000.0f; //kilohertz to hertz
        case 'M': return r * 1e6f; //megahertz to hertz
        default: return r;
    }
}

// generates sine wave signal and fills Signal struct, returns 1 on success, 0 on failure
static int generate_sine_signal(Signal *sig, float amp, float freq, float sr, int cycles)
{
    if (freq <= 0 || sr <= 0 || cycles <= 0) //validate input
    {
        printf("Invalid frequency, sampling rate, or cycles.\n");
        return 0;
    }

    sig->n_samples = (int)((sr / freq) * cycles); //total samples to cover requested cycles
    if (sig->n_samples > MAX_SAMPLES) //limit check
    {
        printf("Too many samples, please reduce cycles or sampling rate.\n"); 
        return 0;
    }

    sig->sampling_rate = sr;
    sig->samples = malloc(sizeof(float) * sig->n_samples); //allocate memory
    if (!sig->samples)
    {
        printf("Memory allocation failed.\n");
        return 0;
    }

    snprintf(sig->type, sizeof(sig->type), "Sine"); //mark signal type
    sig->amplitude = amp;
    sig->frequency = freq;

    for (int i = 0; i < sig->n_samples; i++)
    {
        float t = (float)i / sr; //time for current sample
        sig->samples[i] = amp * sinf(2.0f * PI * freq * t); //sine calculation
    }

    compute_statistics(sig); //compute derived statistics
    return 1;
}

// display signal information and statistics
static void display_signal(const Signal *sig)
{
    printf("*=≈=≈=≈=≈=≈|SIGNAL ANALYSIS|=≈=≈=≈=≈=≈*\n");
    printf("Waveform type: %s\n", sig->type);
    printf("Samples: %d\n", sig->n_samples);
    printf("Sampling rate: %.3f Hz\n", sig->sampling_rate);
    if (sig->frequency > 0)
        printf("Frequency: %.3f Hz\n", sig->frequency);
    printf("Amplitude (peak): %.6f\n", sig->amplitude);
    printf("Min: %.6f\n", sig->min);
    printf("Max: %.6f\n", sig->max);
    printf("Mean (DC offset): %.6f\n", sig->mean);
    printf("RMS: %.6f\n", sig->rms);
    printf("Peak-to-peak: %.6f\n", sig->peak_to_peak);
    printf("***=≈=≈=≈=≈=≈=≈=≈=≈=≈=≈=≈=≈=≈=≈=≈=≈=≈=≈=≈=≈***\n");
}

// handle manual entry of sample values
static void process_manual_signal(void)
{
    Signal sig;
    printf("Enter number of samples: ");
    scanf("%d", &sig.n_samples);

    if (sig.n_samples < 2 || sig.n_samples > MAX_SAMPLES) //validate input
    {
        printf("Invalid number of samples.\n");
        return;
    }

    sig.samples = malloc(sizeof(float) * sig.n_samples); //allocate sample array memory
    if (!sig.samples)
    {
        printf("Memory allocation failed.\n");
        return;
    }

    printf("Enter sampling rate (Hz): ");
    scanf("%f", &sig.sampling_rate);

    printf("Enter %d sample values:\n", sig.n_samples);
    for (int i = 0; i < sig.n_samples; i++)
        scanf("%f", &sig.samples[i]); //read each sample

    snprintf(sig.type, sizeof(sig.type), "Raw Samples"); //mark type
    sig.frequency = 0; //unknown frequency so set to 0 as default

    compute_statistics(&sig); //compute statistics
    display_signal(&sig); //print stats

    free(sig.samples); //free allocated memory
}

// plot signal to PNG file
static void plot_signal(const Signal *sig) {
    double *xs = malloc(sizeof(double) * sig->n_samples); //time axis
    double *ys = malloc(sizeof(double) * sig->n_samples); //amplitude axis

    static int plot_counter = 1;
    char filename[64];
    snprintf(filename, sizeof(filename), "sine_wave_%d.png", plot_counter++);

    if (!xs || !ys) { //check memory allocation
        printf("Memory allocation failed for plotting.\n");
        free(xs);
        free(ys);
        return;
    }

    for (int i = 0; i < sig->n_samples; i++) {
        xs[i] = (double)i / sig->sampling_rate; //convert index to time
        ys[i] = (double)sig->samples[i]; //convert float to double
    }

    RGBABitmapImageReference *imageRef = CreateRGBABitmapImageReference();

    if (!DrawScatterPlot(imageRef, 800.0, 400.0, xs, (size_t)sig->n_samples, ys, (size_t)sig->n_samples, NULL)) {
        printf("Error drawing plot.\n");
    } else {
        ByteArray *pngData = ConvertToPNG(imageRef->image);
        WriteToFile(pngData, filename); //save PNG file
    }

    DeleteImage(imageRef->image); //free image memory
    free(xs);
    free(ys);

    printf("Plot saved as %s\n", filename);
}

// handle interactive sine wave generation
static void process_sine_wave(void)
{
    Signal sig;
    float amp, freq, rate;
    char ampu, frequ, rateu;
    int cycles;

    printf("\n*=≈=≈=≈=≈=≈|Generate Sine Wave|=≈=≈=≈=≈=≈*\n");

    printf("Enter amplitude value: ");
    scanf("%f", &amp);
    printf("Enter amplitude unit (V/m/u): ");
    scanf(" %c", &ampu);
    amp = convert_amp(amp, ampu); //convert to volts

    printf("Enter frequency value: ");
    scanf("%f", &freq);
    printf("Enter frequency unit (H/k/M): ");
    scanf(" %c", &frequ);
    freq = convert_freq(freq, frequ); //converts to hertz

    printf("Enter sampling rate value: ");
    scanf("%f", &rate);
    printf("Enter sampling rate unit (H/k/M): ");
    scanf(" %c", &rateu);
    rate = convert_rate(rate, rateu); //convert to hertz

    printf("Enter number of cycles: ");
    scanf("%d", &cycles);

    if (!generate_sine_signal(&sig, amp, freq, rate, cycles))
        return;

    char fname[] = "sine_wave.png";
    plot_signal(&sig); //save plot as PNG
    display_signal(&sig); //display statistics

    free(sig.samples); //free allocated memory
}

// main starting point for signal analysis menu
void signalanalysis_start(void)
{
    while (1)
    {
        printf("\n*=≈=≈=≈=≈=≈|Signal Frequency Analyser|=≈=≈=≈=≈=≈*\n");
        printf("1. Enter sample values manually\n");
        printf("2. Generate sine wave (with units)\n");
        printf("3. Return to main menu\n");
        printf("Choice: ");

        int choice;
        scanf("%d", &choice);
        while (getchar() != '\n'); //flush leftover newline

        switch (choice)
        {
            case 1: process_manual_signal(); break;
            case 2: process_sine_wave(); break;
            case 3: return; //exit to main menu
            default: printf("Invalid choice.\n");
        }
    }
}