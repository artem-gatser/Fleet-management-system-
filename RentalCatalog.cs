using System;
using System.Collections.Generic;

namespace Rental
{
    public class RentalCatalog<T> where T : IRentable
    {
        private readonly List<T> _items = new();

        public string Name { get; }

        public RentalCatalog(string name)
        {
            Name = name ?? throw new ArgumentNullException(nameof(name));
        }

        public int Count => _items.Count;

        public T this[int index] => _items[index];

        public void Add(T item)
        {
            if (item == null)
            {
                throw new ArgumentNullException(nameof(item));
            }

            _items.Add(item);
        }

        public int CountAvailable()
        {
            int available = 0;
            foreach (var item in _items)
            {
                if (item.IsAvailableForRent)
                {
                    available++;
                }
            }

            return available;
        }

        public List<T> ReleaseAll()
        {
            var released = new List<T>(_items);
            _items.Clear();
            return released;
        }

        // Обобщённый метод внутри обобщённого класса со своим параметром типа U
        public void TakeAllFrom<U>(RentalCatalog<U> source) where U : T
        {
            if (source == null)
            {
                throw new ArgumentNullException(nameof(source));
            }

            foreach (U item in source.ReleaseAll())
            {
                _items.Add(item);
            }
        }
    }
}