/*******************************************************************************
 * Copyright (c) 2026, Bosch Sensortec GmbH
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *     1. Redistributions of source code must retain the above copyright
 *      notice, this list of conditions and the following disclaimer.
 *     2. Redistributions in binary form must reproduce the above copyright
 *       notice, this list of conditions and the following disclaimer in the
 *       documentation and/or other materials provided with the distribution.
 *     3. Neither the name of Bosch Sensortec GmbH nor the
 *       names of its contributors may be used to endorse or promote products
 *       derived from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *******************************************************************************/
/*==============================================================================
  DESCRIPTION

  Implements the driver for the Bosch BMI423 part

  EDIT HISTORY FOR FILE


  when          who     what
  ----------    ---     -----------------------------------------------------------
  05/06/26      ycshi   1.0.0 The first version
  30/06/26      ycshi   1.1.0 Support algorithms, head orientation, step counter, 
                              advanced no motion and head gesture
  13/07/26      ycshi   1.1.1 Update ram patch
  31/08/26      ycshi   1.1.2 Heart-beat feature
  16/11/26      ycshi   1.1.3 Fix several minor issues
  30/11/26      ycshi   1.1.4 Support TAP feature
  17/12/26      ycshi   1.1.5 Support DAHRS algorithm & FIFO
  ============================================================================*/

#ifndef BMI423_DRIVER_VERSION_H
#define BMI423_DRIVER_VERSION_H

#define BMI423_DRIVER_MAJOR        1
#define BMI423_DRIVER_MINOR        1
#define BMI423_DRIVER_REV          5
#define BMI423_DD_ATTRIB_VERSION    (BMI423_DRIVER_MAJOR << 16 | BMI423_DRIVER_MINOR << 8 | BMI423_DRIVER_REV)

#endif /* BMI423_DRIVER_VERSION_H */