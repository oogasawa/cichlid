/* 
 * Time-stamp: <02/07/16 10:40:54 oogasawa> 
 * This file is part of the Cichlid program package. 
 *
 * Copyright (C) 2002 Osamu Ogasawara <oogasawa@ims.u-tokyo.ac.jp>
 *
 *   This program is free software; you can redistribute it and/or modify
 *   it under the terms of the GNU General Public License as published by
 *   the Free Software Foundation; either version 2 of the License, or
 *   (at your option) any later version.
 *
 *   This program is distributed in the hope that it will be useful,
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *   GNU General Public License for more details.
 *
 *   You should have received a copy of the GNU General Public License
 *   along with this program; if not, write to the Free Software
 *   Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
 *
*/



#include <cichlid/cichlid_utils.hpp>

#include <cichlid/simul/map_func.hpp>
#include <cichlid/simul/AbstractPopulation.hpp>
#include <cichlid/simul/AbstractPopulationFactory.hpp>
#include <cichlid/simul/Chromosome.hpp>
#include <cichlid/simul/ChromosomeFactory.hpp>
#include <cichlid/simul/Deme.hpp>
#include <cichlid/simul/DemeFactory.hpp>
#include <cichlid/simul/Gene.hpp>
#include <cichlid/simul/GeneticElement.hpp>
#include <cichlid/simul/GeneticElementFactory.hpp>
#include <cichlid/simul/Identifiers.hpp>
#include <cichlid/simul/InfiniteAlleleGene.hpp>
#include <cichlid/simul/InfiniteAlleleGeneFactory.hpp>
#include <cichlid/simul/InfiniteSiteModel.hpp>
#include <cichlid/simul/IsmNRec.hpp>      
#include <cichlid/simul/IsmNRecFactory.hpp>
#include <cichlid/simul/IsmRec.hpp>      
#include <cichlid/simul/IsmRecFactory.hpp>
#include <cichlid/simul/Organism.hpp>
#include <cichlid/simul/Pedigree.hpp>
#include <cichlid/simul/PedigreeFactory.hpp>
#include <cichlid/simul/Phenotype.hpp>
#include <cichlid/simul/Population.hpp>
#include <cichlid/simul/PopulationFactory.hpp>
#include <cichlid/simul/SimpleDiploidFactory.hpp>
#include <cichlid/simul/SimpleOrganism.hpp>
#include <cichlid/simul/StableGene.hpp>               
#include <cichlid/simul/StableGeneFactory.hpp>        


/*

#include <cichlid/simul/Additive.hpp>
#include <cichlid/simul/DiploidFactory.hpp>
#include <cichlid/simul/Heterogeneity.hpp>
#include <cichlid/simul/HigherOrganism.hpp>
#include <cichlid/simul/Multiplicative.hpp>         
#include <cichlid/simul/ObjectIndex.hpp> 
#include <cichlid/simul/Organism.hpp>               
#include <cichlid/simul/OrganismFactory.hpp>        
#include <cichlid/simul/ParamFreqs.hpp>             
#include <cichlid/simul/ParamIDs.hpp>               
#include <cichlid/simul/PedigreeNode.hpp>           
#include <cichlid/simul/PedigreeFactory.hpp>        
#include <cichlid/simul/Pedigree.hpp>               
#include <cichlid/simul/PenetranceFactor.hpp>         
#include <cichlid/simul/PenetranceFactorFactory.hpp>
#include <cichlid/simul/Pool.hpp>                     
#include <cichlid/simul/PoolFactory.hpp>              
*/

