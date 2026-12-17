# Detector effective center calculator

This util can calculate distances to the gamma-ray detector effective center. They can be used for point-source efficiency calculation from one distance to another.

## Detector effective center calculation

The detector effective center is an additional distance that the gamma-ray (photon) travels from the detector cap to the point where it is absorbed. The inverse square law using the detector effective center for point sources can be written as:

$$
\varepsilon (E_i, r_2) = \varepsilon (E_i, r_1) \frac{(r_1 + efd)^2}{(r_2 + efd(E_i))^2}
$$

where:

$\varepsilon (E_i, r_1)$ -- detector efficiency at energy $E_i$ and source-detector distance $r_1$

$\varepsilon (E_i, r_2)$ -- detector efficiency at energy $E_i$ and source-detector distance $r_2$

$efd(E_i)$ -- detector effective center distance

If we measure the same point source at two different distances, then we can get the formula for calculating the distance to the detector effective center:

$$
efd_i (E_i) = \frac{r_2 - r_1 \sqrt{n_{1i} / n_{2i}}}{\sqrt{n_{1i} / n_{2i}} - 1}
$$

where:

$n_{1i}, n_{2i}$ -- peak count rates at energy $E_i$ and distances $r_1, r_2$

## Usage

- Perform the measurements of one or several point sources at two different distances.
- Enter the distances in cm in the text fields R1 and R2.
- Enter the data from the spectra into the table: line energy in keV, peak count rates for the spectra at distances R1 and R2.
- The data can be saved to a txt-file (File -> Save data).
- Press the "Calculate" button. The efd column will be filled.
- The calculated data can be saved to an efd-file (File -> Save efd), which can be set as a file of distances to the detector effective center in SpectraLine (LSRM).
