//* This file is part of the MOOSE framework
//* https://mooseframework.inl.gov
//*
//* All rights reserved, see COPYRIGHT for full restrictions
//* https://github.com/idaholab/moose/blob/master/COPYRIGHT
//*
//* Licensed under LGPL 2.1, please see LICENSE for details
//* https://www.gnu.org/licenses/lgpl-2.1.html

#ifdef MOOSE_MFEM_ENABLED

#include "MFEMOperatorJacobiSmoother.h"
#include "MFEMProblem.h"

registerMooseObject("MooseApp", MFEMOperatorJacobiSmoother);

InputParameters
MFEMOperatorJacobiSmoother::validParams()
{
  InputParameters params = Moose::MFEM::LinearSolverBase::validParams();
  params.addClassDescription("MFEM solver for performing Jacobi smoothing of the equation system.");

  return params;
}

MFEMOperatorJacobiSmoother::MFEMOperatorJacobiSmoother(const InputParameters & parameters)
  : Moose::MFEM::LinearSolverBase(parameters), Moose::MFEM::LORInterface(parameters)
{
  ConstructSolver();
}

void
MFEMOperatorJacobiSmoother::SetSolverParameters(mfem::Solver & solver)
{
  auto & mfem_solver = static_cast<mfem::OperatorJacobiSmoother &>(solver);
  mfem_solver.iterative_mode = getParam<bool>("use_initial_guess");
}

void
MFEMOperatorJacobiSmoother::ConstructSolver()
{
  auto solver = std::make_unique<mfem::OperatorJacobiSmoother>();
  SetSolverParameters(*solver);
  _solver = std::move(solver);
}

void
MFEMOperatorJacobiSmoother::Update()
{
  Moose::MFEM::LinearSolverBase::Update();
  if (_lor)
    LORInterface::SetupLOR<mfem::OperatorJacobiSmoother>(*this, *_equation_system);
}

#endif
