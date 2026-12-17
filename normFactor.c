/*
  Copyright (C) Jędrzej Kubica, Nicolas Thierry-Mieg, 2025

  This file was written by Jędrzej Kubica and Nicolas Thierry-Mieg
  (CNRS, France) Nicolas.Thierry-Mieg@univ-grenoble-alpes.fr

  This program is free software: you can redistribute it and/or modify it under
  the terms of the GNU General Public License as published by the Free Software
  Foundation, either version 3 of the License, or (at your option) any later version.

  This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY;
  without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
  See the GNU General Public License for more details.

  You should have received a copy of the GNU General Public License along with this program.
  If not, see <https://www.gnu.org/licenses/>.
*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "normFactor.h"
#include "compactAdjacency.h"
#include "mem.h"


/*
  Build and return the normFactorVector corresponding to the provided compact
*/
normFactorVector *buildNormFactorVector(compactAdjacencyMatrix *compact, float alpha) {
    size_t nbNodes = compact->nbNodes;
    size_t sumDegrees = compact->offsets[nbNodes];

    normFactorVector *normFactVec = mallocOrDie(sizeof(normFactorVector), "E: OOM for normFactVector\n");
    normFactVec->data = mallocOrDie(sizeof(float) * sumDegrees, "E: OOM for normFact\n");

    // sumOfOutgoingWeights[i] will be the sum of outgoing weights from node i
    double *sumOfOutgoingWeights = mallocOrDie(nbNodes * sizeof(double), "E: OOM for normFactVector\n");
    // init to 0.0
    for (size_t i = 0; i < nbNodes; i++)
        sumOfOutgoingWeights[i] = 0.0;
    for (size_t offset = 0; offset < sumDegrees; offset++)
        sumOfOutgoingWeights[compact->predecessors[offset]] += compact->weights[offset];

    // set to 0.0 (all-zeroes is not guaranteed to be 0.0)
    for (size_t offset = 0; offset < sumDegrees; offset++)
        normFactVec->data[offset] = 0;

    for (size_t offset = 0; offset < sumDegrees; offset++)
        if (sumOfOutgoingWeights[compact->predecessors[offset]] > 0)
            normFactVec->data[offset] = alpha * compact->weights[offset] * compact->weights[offset]
                / (float)sumOfOutgoingWeights[compact->predecessors[offset]];

    return(normFactVec);
}


void freeNormFactorVector(normFactorVector *normFactVec) {
    free(normFactVec->data);
    free(normFactVec);
}
