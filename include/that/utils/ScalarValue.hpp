#pragma once

#include <that/core/BasicTypes.hpp>

namespace that
{
	template <std::scalar S>
	using WidestScalar = std::conditional<std::integral<S>, typename std::conditional<std::signed_integral<S>, intmax_t, uintmax_t>::type, double>;

	template <std::scalar S>
	using WidestScalar_t = typename WidestScalar<S>::type;

	template <std::scalar S>
	consteval char ScalarCategory()
	{
		return that::concepts::FloatingPoint<S> ? 'f' : (std::signed_integral<S> ? 's' : 'u');
	}

	template <char c>
	using WidestScalarCategory = std::conditional<(c == 'f' || c == 'F'), double, typename std::conditional<(c == 'u' || c == 'U'), uintmax_t, intmax_t>::type>;

	template <char c>
	using WidestScalarCategory_t = typename WidestScalarCategory<c>::type;

	template <size_t size_of>
	struct ScalarValue
	{
		using UInt = typename UIntTypePerSize<size_of>::type;
		using SInt = typename IntTypePerSize<size_of>::type;
		using Float = typename FloatTypePerSize<size_of>::type;

		static const constexpr size_t SizeOf = size_of;

		union
		{
			UInt _u = 0;
			SInt _s;
			Float _f;
		};

		const void* data() const
		{
			return &_u;
		}

		void* data()
		{
			return &_u;
		}

		consteval static size_t size()
		{
			return SizeOf;
		}

		constexpr ScalarValue() noexcept = default;
		constexpr ScalarValue(ScalarValue const&) noexcept = default;

		template <std::scalar S>
		ScalarValue(S x)
		{
			if constexpr (that::concepts::FloatingPoint<S>)
			{
				_f = static_cast<Float>(x);
			}
			else if constexpr (std::signed_integral<S>)
			{
				_s = static_cast<SInt>(x);
			}
			else
			{
				_u = static_cast<UInt>(x);
			}
		}

		template <std::scalar S>
		auto& as()
		{
			if constexpr (that::concepts::FloatingPoint<S>)
			{
				return _f;
			}
			else if constexpr (std::signed_integral<S>)
			{
				return _s;
			}
			else
			{
				return _u;
			}
		}

		template <std::scalar S>
		auto const& as() const
		{
			if constexpr (that::concepts::FloatingPoint<S>)
			{
				return _f;
			}
			else if constexpr (std::signed_integral<S>)
			{
				return _s;
			}
			else
			{
				return _u;
			}
		}
	};
} // namespace that
