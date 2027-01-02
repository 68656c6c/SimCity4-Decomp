// flags: icl
// Origin: Gimex/codex, the EA image library that is linked into the game (S3TC/DXT encoder, names inferred).
#include <math.h>

#pragma code_seg(".text$00A5B770")
// Main direction of the points, which are given relative to their mean: the eigenvector of the largest eigenvalue of
// their covariance matrix. The matrix is raised to a high power by repeated squaring; only the upper half is kept.
extern "C" void FindMainAxis(int count, double (*points)[3], double *axis)
{
    static double m[3][3];
    static double sq[3][3];
    static double trace;
    static double invLength;
    int i, j, k, largest;
    double scale;

    m[0][0] = m[0][1] = m[0][2] = m[1][1] = m[1][2] = m[2][2] = 0.0;
    for (i = 0; i < count; i++) {
        m[0][0] += points[i][0] * points[i][0];
        m[0][1] += points[i][0] * points[i][1];
        m[0][2] += points[i][0] * points[i][2];
        m[1][1] += points[i][1] * points[i][1];
        m[1][2] += points[i][1] * points[i][2];
        m[2][2] += points[i][2] * points[i][2];
    }
    for (k = 0; k < 3; k++) {
        trace = m[0][0] + m[1][1] + m[2][2];
        scale = 3.5 / trace;
        for (i = 0; i < 3; i++)
            for (j = i; j < 3; j++)
                m[i][j] *= scale;
        for (i = 0; i < 4; i++) {
            sq[0][0] = m[0][0] * m[0][0] + m[0][1] * m[0][1] + m[0][2] * m[0][2];
            sq[0][1] = m[0][0] * m[0][1] + m[0][1] * m[1][1] + m[0][2] * m[1][2];
            sq[0][2] = m[0][0] * m[0][2] + m[0][1] * m[1][2] + m[0][2] * m[2][2];
            sq[1][1] = m[0][1] * m[0][1] + m[1][1] * m[1][1] + m[1][2] * m[1][2];
            sq[1][2] = m[0][1] * m[0][2] + m[1][1] * m[1][2] + m[1][2] * m[2][2];
            sq[2][2] = m[0][2] * m[0][2] + m[1][2] * m[1][2] + m[2][2] * m[2][2];
            m[0][0] = sq[0][0] * sq[0][0] + sq[0][1] * sq[0][1] + sq[0][2] * sq[0][2];
            m[0][1] = sq[0][0] * sq[0][1] + sq[0][1] * sq[1][1] + sq[0][2] * sq[1][2];
            m[0][2] = sq[0][0] * sq[0][2] + sq[0][1] * sq[1][2] + sq[0][2] * sq[2][2];
            m[1][1] = sq[0][1] * sq[0][1] + sq[1][1] * sq[1][1] + sq[1][2] * sq[1][2];
            m[1][2] = sq[0][1] * sq[0][2] + sq[1][1] * sq[1][2] + sq[1][2] * sq[2][2];
            m[2][2] = sq[0][2] * sq[0][2] + sq[1][2] * sq[1][2] + sq[2][2] * sq[2][2];
        }
    }
    if (m[0][0] > m[1][1])
        largest = m[0][0] > m[2][2] ? 0 : 2;
    else
        largest = m[1][1] > m[2][2] ? 1 : 2;
    invLength = 1.0 / sqrt(m[largest][largest]);
    for (i = 0; i < largest; i++)
        axis[i] = sq[i][largest] * invLength;
    for (; i < 3; i++)
        axis[i] = sq[largest][i] * invLength;
}
#pragma code_seg()
#pragma code_seg(".text$00A5BCD0")
// Finds the two points that are farthest apart and returns the unit vector from the second to the first in axis.
extern "C" void FindLongestAxis(int count, double (*points)[3], double *axis)
{
    static double distSq;
    static double invLength;
    int i, j, first = 0, second = 0;
    double maxDistSq = 0.0, dx, dy, dz;

    for (i = 0; i < count; i++) {
        for (j = i; j < count; j++) {
            dx = points[i][0] - points[j][0];
            dy = points[i][1] - points[j][1];
            dz = points[i][2] - points[j][2];
            distSq = dx * dx + dy * dy + dz * dz;
            if (distSq > maxDistSq) {
                maxDistSq = distSq;
                first = i;
                second = j;
            }
        }
    }
    invLength = 1.0 / sqrt(maxDistSq);
    axis[0] = (points[first][0] - points[second][0]) * invLength;
    axis[1] = (points[first][1] - points[second][1]) * invLength;
    axis[2] = (points[first][2] - points[second][2]) * invLength;
}
#pragma code_seg()
