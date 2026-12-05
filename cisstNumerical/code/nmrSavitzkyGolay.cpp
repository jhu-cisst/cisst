// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Simon Leonard
// Created on: 2013-06-11
//
// Copyright (c) 2013-2014 Johns Hopkins University

#include <cisstNumerical/nmrSavitzkyGolay.h>
#include <cisstNumerical/nmrInverse.h>

vctDynamicVector<double>
CISST_EXPORT nmrSavitzkyGolay( int M,
                               int D,
                               int NL,
                               int NR ){

  vctDynamicMatrix<double> A( NL+NR+1, M+1, 0.0, VCT_COL_MAJOR );
  vctDynamicVector<double> b( M, 0.0 );

  for( int t=-NL; t<=NR; t++ ){
    double tk=1.0;
    A[ t+NL ][ 0 ] = tk;
    for( int k=1; k<M+1; k++ ){
      tk *= t;
      A[ t+NL ][ k ] = tk;
    }
  }

  vctDynamicMatrix<double> ATA = A.Transpose() * A;
  nmrInverse( ATA );
  vctDynamicMatrix<double> ATAAT = ATA * A.Transpose();

  vctDynamicVector<double> c( NL+NR+1, 0.0 );

  for( int n=0; n<NL+NR+1; n++ ){
    vctDynamicVector<double> en( NL+NR+1, 0.0 );
    en[n] = 1.0;

    vctDynamicVector<double> x = ATAAT * en;
    c[n] = x[D];
  }

  double frac=1.0;
  if( 1 < D ){
    for( int i=1; i<=D; i++ ){
      frac *= i;
    }
  }

  return c*frac;

}
