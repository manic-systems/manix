#pragma once
#include "nix/cmd/command.hh"
#include "nix/main/shared.hh"

using namespace nix;


template<class ActivatableCommand>
ActivatableBuildCommand<ActivatableCommand>::ActivatableBuildCommand()
{ };

template<class ActivatableCommand>
void ActivatableBuildCommand<ActivatableCommand>::runActivatable(ref<Store> store, ref<Installable> installable)
{
    if (dryRun) {
        std::vector<std::shared_ptr<Installable>> installableContext;
        installableContext.emplace_back(installable);
        std::vector<DerivedPath> pathsToBuild;

        for (auto & i : installableContext) {
            auto b = i->toDerivedPaths();
            for (auto & b : i->toDerivedPaths())
                pathsToBuild.push_back(b.path);
        }
        printMissing(store, pathsToBuild, lvlError);
        return;
    }

    auto out = ActivatableCommand::buildActivatable(store, installable);

    BuiltPaths builtPaths{BuiltPath::Opaque{out}};

    createOutLinksMaybe(builtPaths, store);

    printOutPathsMaybe(builtPaths, store);
}

template<class ActivatableCommand>
ActivationCommand<ActivatableCommand>::ActivationCommand(std::string activationType, std::string selfCommandName)
    : activationType(activationType),
      selfCommandName(selfCommandName)
{ }
