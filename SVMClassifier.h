#pragma once
#include <cstdarg>
namespace Eloquent {
    namespace ML {
        namespace Port {
            class SVM {
                public:
                    /**
                    * Predict class for features vector
                    */
                    int predict(float *x) {
                        float kernels[41] = { 0 };
                        float decisions[1] = { 0 };
                        int votes[2] = { 0 };
                        kernels[0] = compute_kernel(x,   0.192495004347  , -1.454267357669  , 0.972702367899  , -1.305821350043 );
                        kernels[1] = compute_kernel(x,   0.71277149449  , -1.506265383145  , -1.34207041139  , -0.003777954748 );
                        kernels[2] = compute_kernel(x,   1.018151173487  , 2.549580603987  , -1.34207041139  , -0.589360940685 );
                        kernels[3] = compute_kernel(x,   -0.486126504534  , -1.610261434097  , -0.107524929102  , 2.141116047381 );
                        kernels[4] = compute_kernel(x,   1.063392607412  , 1.041637865181  , -0.416161299674  , -0.596091779604 );
                        kernels[5] = compute_kernel(x,   0.192495004347  , -1.454267357669  , 0.972702367899  , -1.305821350043 );
                        kernels[6] = compute_kernel(x,   1.018151173487  , 2.549580603987  , -1.34207041139  , -0.589360940685 );
                        kernels[7] = compute_kernel(x,   -0.293850410351  , -1.506265383145  , 1.127020553185  , -0.071086343936 );
                        kernels[8] = compute_kernel(x,   1.1312547583  , -1.506265383145  , -1.34207041139  , -1.018638889507 );
                        kernels[9] = compute_kernel(x,   1.119944399819  , -1.194277230289  , -0.261843114388  , 1.641538225407 );
                        kernels[10] = compute_kernel(x,   0.71277149449  , -1.506265383145  , -1.34207041139  , -0.003777954748 );
                        kernels[11] = compute_kernel(x,   0.350840023086  , -1.090281179337  , -0.724797670246  , -0.348546481589 );
                        kernels[12] = compute_kernel(x,   0.305598589161  , 0.365663533993  , -1.033434040818  , 1.595918094957 );
                        kernels[13] = compute_kernel(x,   0.305598589161  , 0.365663533993  , -1.033434040818  , 1.595918094957 );
                        kernels[14] = compute_kernel(x,   0.950289022598  , -1.558263408621  , 0.972702367899  , 2.241330760172 );
                        kernels[15] = compute_kernel(x,   -0.180746825538  , -0.622298950052  , 1.127020553185  , -1.029856954372 );
                        kernels[16] = compute_kernel(x,   0.724081852971  , 0.209669457565  , 1.127020553185  , 1.040249948659 );
                        kernels[17] = compute_kernel(x,   0.350840023086  , -1.090281179337  , -0.724797670246  , -0.348546481589 );
                        kernels[18] = compute_kernel(x,   -0.327781485795  , -0.986285128384  , -1.187752226104  , 1.090357305055 );
                        kernels[19] = compute_kernel(x,   1.063392607412  , 1.041637865181  , -0.416161299674  , -0.596091779604 );
                        kernels[20] = compute_kernel(x,   1.052082248931  , -0.25831277172  , -0.57047948496  , 0.75830258506 );
                        kernels[21] = compute_kernel(x,   0.181184645866  , -0.830291051956  , -0.261843114388  , -0.424081451678 );
                        kernels[22] = compute_kernel(x,   0.181184645866  , -0.830291051956  , -0.261843114388  , -0.424081451678 );
                        kernels[23] = compute_kernel(x,   0.181184645866  , -0.830291051956  , -0.261843114388  , -0.424081451678 );
                        kernels[24] = compute_kernel(x,   0.181184645866  , -0.830291051956  , -0.261843114388  , -0.424081451678 );
                        kernels[25] = compute_kernel(x,   0.181184645866  , -0.830291051956  , -0.261843114388  , -0.424081451678 );
                        kernels[26] = compute_kernel(x,   0.181184645866  , -0.830291051956  , -0.261843114388  , -0.424081451678 );
                        kernels[27] = compute_kernel(x,   0.181184645866  , -0.830291051956  , -0.261843114388  , -0.424081451678 );
                        kernels[28] = compute_kernel(x,   0.181184645866  , -0.830291051956  , -0.261843114388  , -0.424081451678 );
                        kernels[29] = compute_kernel(x,   0.181184645866  , -0.830291051956  , -0.261843114388  , -0.424081451678 );
                        kernels[30] = compute_kernel(x,   0.181184645866  , -0.830291051956  , -0.261843114388  , -0.424081451678 );
                        kernels[31] = compute_kernel(x,   1.052082248931  , -0.25831277172  , -0.57047948496  , 0.75830258506 );
                        kernels[32] = compute_kernel(x,   1.052082248931  , -0.25831277172  , -0.57047948496  , 0.75830258506 );
                        kernels[33] = compute_kernel(x,   0.181184645866  , -0.830291051956  , -0.261843114388  , -0.424081451678 );
                        kernels[34] = compute_kernel(x,   1.052082248931  , -0.25831277172  , -0.57047948496  , 0.75830258506 );
                        kernels[35] = compute_kernel(x,   1.052082248931  , -0.25831277172  , -0.57047948496  , 0.75830258506 );
                        kernels[36] = compute_kernel(x,   0.181184645866  , -0.830291051956  , -0.261843114388  , -0.424081451678 );
                        kernels[37] = compute_kernel(x,   1.052082248931  , -0.25831277172  , -0.57047948496  , 0.75830258506 );
                        kernels[38] = compute_kernel(x,   1.052082248931  , -0.25831277172  , -0.57047948496  , 0.75830258506 );
                        kernels[39] = compute_kernel(x,   1.052082248931  , -0.25831277172  , -0.57047948496  , 0.75830258506 );
                        kernels[40] = compute_kernel(x,   1.052082248931  , -0.25831277172  , -0.57047948496  , 0.75830258506 );
                        float decision = -0.568410701009;
                        decision = decision - ( + kernels[0] * -1.0  + kernels[1] * -1.0  + kernels[2] * -1.0  + kernels[3] * -1.0  + kernels[4] * -1.0  + kernels[5] * -1.0  + kernels[6] * -0.820904413642  + kernels[7] * -1.0  + kernels[8] * -1.0  + kernels[9] * -1.0  + kernels[10] * -1.0  + kernels[11] * -1.0  + kernels[12] * -0.705666214112  + kernels[13] * -1.0  + kernels[14] * -1.0  + kernels[15] * -1.0  + kernels[16] * -0.056616313603  + kernels[17] * -1.0  + kernels[18] * -1.0  + kernels[19] * -1.0 );
                        decision = decision - ( + kernels[20] * 0.169647612228  + kernels[21] * 0.031030302349  + kernels[22] * 1.0  + kernels[23] * 1.0  + kernels[24] * 1.0  + kernels[25] * 1.0  + kernels[26] * 1.0  + kernels[27] * 1.0  + kernels[28] * 1.0  + kernels[29] * 1.0  + kernels[30] * 1.0  + kernels[31] * 0.842072691212  + kernels[32] * 1.0  + kernels[33] * 1.0  + kernels[34] * 1.0  + kernels[35] * 1.0  + kernels[36] * 0.540436335569  + kernels[37] * 1.0  + kernels[38] * 1.0  + kernels[39] * 1.0  + kernels[40] * 1.0 );

                        return decision > 0 ? 0 : 1;
                    }

                protected:
                    /**
                    * Compute kernel between feature vector and support vector.
                    * Kernel type: linear
                    */
                    float compute_kernel(float *x, ...) {
                        va_list w;
                        va_start(w, 4);
                        float kernel = 0.0;

                        for (uint16_t i = 0; i < 4; i++) {
                            kernel += x[i] * va_arg(w, double);
                        }

                        return kernel;
                    }
                };
            }
        }
    }